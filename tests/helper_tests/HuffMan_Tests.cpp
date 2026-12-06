//
// Created by Cameron Taylor on 26/11/2026.
//
#include <fstream>
#include <memory>
#include <queue>
#include <gtest/gtest.h>
#include "../../src/helper_lib/Compression/HuffMan/HuffManEncoding.h"
#include "../../../../src/helper_lib/Compression/LZ77.h"
using HuffManPriorityQueue = std::priority_queue<HuffManNodePtr, std::vector<HuffManNodePtr>, HuffManNodeComparisons>;

// test a full huffman decoding
TEST(HuffManEncoding, FullEncode) {
    namespace fs = std::filesystem;
    const fs::path test_dir =fs::path(__FILE__).parent_path();
    const fs::path out_path = test_dir / "huffman.dat";
    std::string text = "aaaChloe";

    HuffManEncoding::encode(text, out_path.c_str());

    std::ifstream inFile(out_path,std::ios::binary);
    ASSERT_TRUE(inFile.is_open());
    uint32_t size, codeWordPairs;
    inFile.read(reinterpret_cast<char*>(&size), sizeof(size));
    inFile.read(reinterpret_cast<char*>(&codeWordPairs), sizeof(codeWordPairs));

    char C, a, e, h, l, o;
    uint8_t Cl, al, el, hl, ll, ol;
    ASSERT_EQ(size, 8);
    ASSERT_EQ(codeWordPairs, 6);

    inFile.read(&a, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&al), sizeof(uint8_t));
    ASSERT_EQ(a, 'a');
    ASSERT_EQ(al, 2);

    inFile.read(&o, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&ol), sizeof(uint8_t));
    ASSERT_EQ(o, 'o');
    ASSERT_EQ(ol, 2);

    inFile.read(&C, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&Cl), sizeof(uint8_t));
    ASSERT_EQ(C, 'C');
    ASSERT_EQ(Cl, 3);

    inFile.read(&e, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&el), sizeof(uint8_t));
    ASSERT_EQ(e, 'e');
    ASSERT_EQ(el, 3);

    ASSERT_FALSE(inFile.eof());

    inFile.read(&h, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&hl), sizeof(uint8_t));
    ASSERT_EQ(h, 'h');
    ASSERT_EQ(hl, 3);

    inFile.read(&l, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&ll), sizeof(uint8_t));
    ASSERT_EQ(l, 'l');
    ASSERT_EQ(ll, 3);

    /*
     * dictionary should be a: 00, o: 01
     * C: 100 e:101 h:110 l: 111
     * then aaaChloe should be 00000010011011101101 is 20 bits
     * read will be 64 shifted right 44 bits gives above
     * which is 8192 + 1024 + 512 + 128 + 64 + 32 + 8 + 4 + 1 = 9965
     */

    uint64_t word;
    inFile.read(reinterpret_cast<char*>(&word), sizeof(uint64_t));
    word = word >> 44;
    ASSERT_EQ(word, 9965);
    std::filesystem::remove(out_path);
}

// test constructing huffman header
TEST(HuffManEncoding, HeaderConstruction) {
    namespace fs = std::filesystem;
    const fs::path test_dir = fs::path(__FILE__).parent_path();
    const fs::path out_path = fs::path(test_dir / "HuffmanHeaderTest.dat");
    std::string text = "aaaChloe";
    std::ofstream outFile(out_path,std::ios::binary | std::ios::trunc);
    ASSERT_TRUE(outFile.is_open());
    HuffManEncoding::HuffManCodeBook book;
    book['C'] = HuffManEncoding::HuffManCodeWord(0,2);
    book['a'] = HuffManEncoding::HuffManCodeWord(1,2);
    book['e'] = HuffManEncoding::HuffManCodeWord(4,3);
    book['h'] = HuffManEncoding::HuffManCodeWord(5,3);
    book['l'] = HuffManEncoding::HuffManCodeWord(6,3);
    book['o'] = HuffManEncoding::HuffManCodeWord(7,3);
    uint32_t totalChars = 8;
    HuffManEncoding::huffManHeaderConstruction(outFile, book, totalChars);
    outFile.close();

    std::ifstream inFile(out_path,std::ios::binary);
    ASSERT_TRUE(inFile.is_open());
    uint32_t size;
    uint32_t codeWordPairs;
    char C, a, e, h, l, o;
    uint8_t Cl, al, el, hl, ll, ol;
    inFile.read(reinterpret_cast<char*>(&size), sizeof(size));
    inFile.read(reinterpret_cast<char*>(&codeWordPairs), sizeof(codeWordPairs));
    ASSERT_EQ(size, totalChars);
    ASSERT_EQ(codeWordPairs, book.size());

    inFile.read(&C, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&Cl), sizeof(uint8_t));
    ASSERT_EQ(C, 'C');
    ASSERT_EQ(Cl, 2);

    inFile.read(&a, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&al), sizeof(uint8_t));
    ASSERT_EQ(a, 'a');
    ASSERT_EQ(al, 2);

    inFile.read(&e, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&el), sizeof(uint8_t));
    ASSERT_EQ(e, 'e');
    ASSERT_EQ(el, 3);

    inFile.read(&h, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&hl), sizeof(uint8_t));
    ASSERT_EQ(h, 'h');
    ASSERT_EQ(hl, 3);

    ASSERT_FALSE(inFile.eof());

    inFile.read(&l, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&ll), sizeof(uint8_t));
    ASSERT_EQ(l, 'l');
    ASSERT_EQ(ll, 3);

    inFile.read(&o, sizeof(char));
    inFile.read(reinterpret_cast<char*>(&ol), sizeof(uint8_t));
    ASSERT_EQ(o, 'o');
    ASSERT_EQ(ol, 3);

    ASSERT_EQ(inFile.peek(), std::char_traits<char>::eof());
    inFile.close();

    std::filesystem::remove(out_path);
}

// Test frequency counts being pulled out of PQ for string "This is a tests @@#$><"
TEST(HuffmanEncoding, getFrequencies) {
    std::string testStr = "This is a test @@#$><";
    HuffManPriorityQueue pq = HuffManEncoding::get_frequencies(HuffManEncoding::count_frequencies(testStr));
    int results[] = {1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 3, 4};
    int i = 0;
    while (!pq.empty()) {
        //std::cout << pq.top().first << " " << pq.top().second << std::endl;
        ASSERT_EQ(results[i], pq.top().get()->getVal());
        i++;
        pq.pop();
    }
}

// Test empty string returns empty pq
TEST(HuffmanEncoding, emptyFrequencies) {
    ASSERT_TRUE(HuffManEncoding::get_frequencies(HuffManEncoding::count_frequencies("")).empty());
}

// test huffman tree constructuction
TEST(HuffmanEncoding, constructHuffManTree1) {
    HuffManPriorityQueue pq;
    pq.push(std::make_shared<HuffManNode>(1, 'a'));
    pq.push(std::make_shared<HuffManNode>(1, 'b'));
    pq.push(std::make_shared<HuffManNode>(9, 'c'));
    pq.push(std::make_shared<HuffManNode>(4, 'd'));
    pq.push(std::make_shared<HuffManNode>(8, 'e'));
    HuffManNodePtr head = HuffManEncoding::constructHuffManTree(pq);
    ASSERT_NE(head, nullptr);

    //head
    ASSERT_EQ(head->getVal(), 23);
    ASSERT_EQ(head->getChar(), '\0');

    //Depth 1
    HuffManNodePtr l = head->getLeftChild();
    HuffManNodePtr r = head->getRightChild();
    ASSERT_TRUE(r->getBit());
    ASSERT_FALSE(l->getBit());
    ASSERT_EQ(l->getChar(), 'c');
    ASSERT_EQ(l->getVal(), 9);
    ASSERT_EQ(r->getChar(), '\0');
    ASSERT_EQ(r->getVal(), 14);

    //Depth 2
    HuffManNodePtr ll = l->getLeftChild();
    HuffManNodePtr lr = l->getRightChild();
    HuffManNodePtr rr = r->getRightChild();
    HuffManNodePtr rl = r->getLeftChild();
    ASSERT_EQ(ll, nullptr);
    ASSERT_EQ(lr, nullptr);
    ASSERT_EQ(rr->getVal(), 8);
    ASSERT_EQ(rr->getChar(), 'e');
    ASSERT_EQ(rl->getVal(), 6);
    ASSERT_EQ(rl->getChar(), '\0');

    //Depth 3
    HuffManNodePtr rll = rl->getLeftChild();
    HuffManNodePtr rlr = rl->getRightChild();
    HuffManNodePtr rrr = rr->getRightChild();
    ASSERT_EQ(rrr, nullptr);
    ASSERT_EQ(rll->getVal(), 2);
    ASSERT_EQ(rll->getChar(), '\0');
    ASSERT_EQ(rlr->getVal(), 4);
    ASSERT_EQ(rlr->getChar(), 'd');

    //Depth 4
    HuffManNodePtr rlrl = rlr->getLeftChild();
    HuffManNodePtr rlll = rll->getLeftChild();
    HuffManNodePtr rllr = rll->getRightChild();
    ASSERT_EQ(rlrl, nullptr);
    ASSERT_EQ(rlll->getVal(), 1);
    ASSERT_EQ(rlll->getChar(), 'a');
    ASSERT_EQ(rllr->getVal(), 1);
    ASSERT_EQ(rllr->getChar(), 'b');
}

//test left right property of huffman tree
TEST(HuffmanEncoding, constructHuffManTreeLeftChild0RC1) {
    HuffManPriorityQueue pq;
    pq.push(std::make_shared<HuffManNode>(1, 'a'));
    pq.push(std::make_shared<HuffManNode>(2, 'b'));
    pq.push(std::make_shared<HuffManNode>(3, 'c'));
    pq.push(std::make_shared<HuffManNode>(4, 'd'));
    pq.push(std::make_shared<HuffManNode>(5, 'e'));
    HuffManNodePtr head = HuffManEncoding::constructHuffManTree(pq);
    HuffManNodePtr left = head->getLeftChild();
    HuffManNodePtr right = head->getRightChild();

    ASSERT_TRUE(right->getBit());
    ASSERT_FALSE(left->getBit());

    ASSERT_FALSE(left->getLeftChild()->getBit());
    ASSERT_TRUE(left->getRightChild()->getBit());
    ASSERT_FALSE(right->getLeftChild()->getBit());
    ASSERT_TRUE(right->getRightChild()->getBit());
}

//test huffman tree construction with empty pq
TEST(HuffmanEncoding, constructHuffManTreeEmpty) {
    HuffManPriorityQueue pq;
    ASSERT_EQ(HuffManEncoding::constructHuffManTree(pq), nullptr);
}

//test codebook construction
TEST(HuffmanEncoding, constructHuffManCodeBook) {
    const HuffManNodePtr head = std::make_shared<HuffManNode>(1, '\0');
    const HuffManNodePtr l = std::make_shared<HuffManNode>(1, 'a');
    const HuffManNodePtr r = std::make_shared<HuffManNode>(1, '\0');
    head->setLeftChild(l);
    head->setRightChild(r);

    const HuffManNodePtr rl = std::make_shared<HuffManNode>(1, 'b');
    const HuffManNodePtr rr = std::make_shared<HuffManNode>(1, 'c');
    r->setLeftChild(rl);
    r->setRightChild(rr);

    HuffManEncoding::HuffManCodeBook codeBook = HuffManEncoding::constructHuffManCodeBook(head);
    ASSERT_EQ(codeBook['a'], HuffManEncoding::HuffManCodeWord(0,1));
    ASSERT_EQ(codeBook['b'], HuffManEncoding::HuffManCodeWord(2,2));
    ASSERT_EQ(codeBook['c'], HuffManEncoding::HuffManCodeWord(3,2));
}

//test conicalConstruction for encoding
TEST(HuffmanEncoding, conincalConstruction) {
    HuffManEncoding::HuffManEncodingPQ pq;

    const HuffManNodePtr nA = std::make_shared<HuffManNode>(1, 'a');
    const HuffManNodePtr nB = std::make_shared<HuffManNode>(1, 'B');
    const HuffManNodePtr nC = std::make_shared<HuffManNode>(1, 'c');
    const HuffManNodePtr nD = std::make_shared<HuffManNode>(1, 'd');
    const HuffManNodePtr nX = std::make_shared<HuffManNode>(1, 'X');
    const HuffManNodePtr nx = std::make_shared<HuffManNode>(1, 'x');
    const HuffManNodePtr nY = std::make_shared<HuffManNode>(1, 'y');
    const HuffManNodePtr nZ = std::make_shared<HuffManNode>(1, 'z');
    HuffManEncoding::HuffManQueuePair e1 = HuffManEncoding::HuffManQueuePair(nA, 7);
    HuffManEncoding::HuffManQueuePair e2 = HuffManEncoding::HuffManQueuePair(nB, 3);
    HuffManEncoding::HuffManQueuePair e3 = HuffManEncoding::HuffManQueuePair(nC, 3);
    HuffManEncoding::HuffManQueuePair e4 = HuffManEncoding::HuffManQueuePair(nD, 7);
    HuffManEncoding::HuffManQueuePair e5 = HuffManEncoding::HuffManQueuePair(nX, 8);
    HuffManEncoding::HuffManQueuePair e6 = HuffManEncoding::HuffManQueuePair(nx, 2);
    HuffManEncoding::HuffManQueuePair e7 = HuffManEncoding::HuffManQueuePair(nY, 7);
    HuffManEncoding::HuffManQueuePair e8 = HuffManEncoding::HuffManQueuePair(nZ, 8);
    pq.push(e1);
    pq.push(e2);
    pq.push(e3);
    pq.push(e4);
    pq.push(e5);
    pq.push(e6);
    pq.push(e7);
    pq.push(e8);

    HuffManEncoding::HuffManCodeBook codeBook = HuffManEncoding::ConicalHuffManEncoding(pq);
    ASSERT_EQ(codeBook.size(), 8);
    ASSERT_EQ(codeBook['x'], HuffManEncoding::HuffManCodeWord(0, 2));
    ASSERT_EQ(codeBook['c'], HuffManEncoding::HuffManCodeWord(3, 3));
    ASSERT_EQ(codeBook['B'], HuffManEncoding::HuffManCodeWord(2, 3));
    ASSERT_EQ(codeBook['a'], HuffManEncoding::HuffManCodeWord(64, 7));
    ASSERT_EQ(codeBook['d'], HuffManEncoding::HuffManCodeWord(65, 7));
    ASSERT_EQ(codeBook['y'], HuffManEncoding::HuffManCodeWord(66, 7));
    ASSERT_EQ(codeBook['X'], HuffManEncoding::HuffManCodeWord(134, 8));
    ASSERT_EQ(codeBook['z'], HuffManEncoding::HuffManCodeWord(135, 8));
}

// test decoder construction given a header for "loony toons loopy".
TEST(HuffmanEncoding, readHuffManConincalDecoder) {
    namespace fs = std::filesystem;
    const fs::path filePath = fs::path(__FILE__).parent_path();
    const auto testPath = fs::path(filePath / "readEmptyConicalDecoderTest.dat");
    std::ofstream outFile(testPath.string(), std::ios::binary | std::ios::trunc);
    uint32_t totalPairs = 6;
    char o = 'o', n ='n', p ='p', y ='y', l ='l', s = 's';
    uint8_t ol = 1, nl = 3, pl =3, yl =3, ll = 4, sl =4;
    outFile.write(reinterpret_cast<char *>(&totalPairs), sizeof(totalPairs));
    outFile.write((&o), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&ol), sizeof(uint8_t));
    outFile.write((&n), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&nl), sizeof(uint8_t));
    outFile.write((&p), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&pl), sizeof(uint8_t));
    outFile.write((&y), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&yl), sizeof(uint8_t));
    outFile.write((&l), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&ll), sizeof(uint8_t));
    outFile.write((&s), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&sl), sizeof(uint8_t));
    outFile.close();

    std::ifstream inFile(testPath.string(), std::ios::binary);
    auto decoderTuple = HuffManEncoding::readHuffManConincalDecoder(inFile);
    std::vector<char> symbols = std::get<0>(decoderTuple);
    std::vector<int> firstSymbolsOfLength = std::get<1>(decoderTuple);
    std::vector<int> firstCodeWordOfLength = std::get<2>(decoderTuple);
    std::vector<int> CodeWordsOfLength = std::get<3>(decoderTuple);

    //test symbols
    ASSERT_EQ(symbols[0], 'o');
    ASSERT_EQ(symbols[1], 'n');
    ASSERT_EQ(symbols[2], 'p');
    ASSERT_EQ(symbols[3], 'y');
    ASSERT_EQ(symbols[4], 'l');
    ASSERT_EQ(symbols[5], 's');

    //test firstSybolsOfLength
    ASSERT_EQ(firstSymbolsOfLength[0], -1);
    ASSERT_EQ(firstSymbolsOfLength[1], 0);
    ASSERT_EQ(firstSymbolsOfLength[2], -1);
    ASSERT_EQ(firstSymbolsOfLength[3], 1);
    ASSERT_EQ(firstSymbolsOfLength[4], 4);
    ASSERT_EQ(firstSymbolsOfLength[5], -1);

    //test fristCodeWordOf length
    ASSERT_EQ(firstCodeWordOfLength[0], -1);
    ASSERT_EQ(firstCodeWordOfLength[1], 0);
    ASSERT_EQ(firstCodeWordOfLength[2], -1);
    ASSERT_EQ(firstCodeWordOfLength[3], 4);
    ASSERT_EQ(firstCodeWordOfLength[4], 14);
    ASSERT_EQ(firstCodeWordOfLength[5], -1);

    //test codeWordsOfLength
    ASSERT_EQ(CodeWordsOfLength[0], -1);
    ASSERT_EQ(CodeWordsOfLength[1], 1);
    ASSERT_EQ(CodeWordsOfLength[2], -1);
    ASSERT_EQ(CodeWordsOfLength[3], 3);
    ASSERT_EQ(CodeWordsOfLength[4], 2);
    ASSERT_EQ(CodeWordsOfLength[5], -1);

    fs::remove(testPath.string());
}

//test huffMan Conical decoder construction if empty file is given should return empty arrays
TEST(HuffmanEncoding, readEmptyHuffManConincalDecoder) {
    namespace fs = std::filesystem;
    fs::path filePath = fs::path(__FILE__).parent_path();
    fs::path testPath = fs::path(filePath / "readEmptyConicalDecoderTest");
    std::ofstream outFile(testPath.string(), std::ios::binary | std::ios::trunc);

    std::ifstream inFile(testPath.string(), std::ios::binary);

    auto decoderTuple = HuffManEncoding::readHuffManConincalDecoder(inFile);
    std::vector<char> symbols = std::get<0>(decoderTuple);
    std::vector<int> firstSymbolsOfLength = std::get<1>(decoderTuple);
    std::vector<int> firstCodeWordOfLength = std::get<2>(decoderTuple);
    std::vector<int> CodeWordsOfLength = std::get<3>(decoderTuple);

    ASSERT_EQ(symbols.size(), 0);

    for (int i = 0; i < 256; i++) {
        ASSERT_EQ(firstSymbolsOfLength[i], -1);
        ASSERT_EQ(firstCodeWordOfLength[i], -1);
        ASSERT_EQ(CodeWordsOfLength[i], -1);
    }

    fs::remove(testPath.string());
}

//test decode simple "loonyoonsloopy" file
TEST(HuffManEncoding, decodeSimple) {
    namespace fs = std::filesystem;
    const fs::path filePath = fs::path(__FILE__).parent_path();
    const auto testPath = fs::path(filePath / "encodeSimpleDecodeTest.dat");
    std::ofstream outFile(testPath.string(), std::ios::binary | std::ios::trunc);
    uint32_t totalPairs = 6;
    uint32_t totalChars = 14;
    outFile.write(reinterpret_cast<char *>(&totalChars), sizeof(uint32_t));
    char o = 'o', n ='n', p ='p', y ='y', l ='l', s = 's';
    uint8_t ol = 1, nl = 3, pl =3, yl =3, ll = 4, sl =4;
    outFile.write(reinterpret_cast<char *>(&totalPairs), sizeof(totalPairs));
    outFile.write((&o), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&ol), sizeof(uint8_t));
    outFile.write((&n), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&nl), sizeof(uint8_t));
    outFile.write((&p), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&pl), sizeof(uint8_t));
    outFile.write((&y), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&yl), sizeof(uint8_t));
    outFile.write((&l), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&ll), sizeof(uint8_t));
    outFile.write((&s), sizeof(char));
    outFile.write(reinterpret_cast<char *>(&sl), sizeof(uint8_t));
    uint64_t sentence = 16312881274538688512ULL;
    outFile.write(reinterpret_cast<char *>(&sentence), sizeof(uint64_t));
    outFile.close();

    fs::path inPath = fs::path(filePath / "result.cpp" );
    HuffManEncoding::decode(testPath.string(), inPath.string());

    std::ifstream inFile(inPath.string());
    for (char c : std::string_view{"loonyoopsloopy"}) {
        char r = static_cast<char>(inFile.get());
        ASSERT_EQ(r, c);
    }

    char r = static_cast<char>(inFile.get());
    std::cout << r;
    ASSERT_TRUE(inFile.eof());
    inFile.close();
    fs::remove(testPath.string());
    fs::remove(inPath.string());
}

// full huffmanencode and decode text lowerCase Only
TEST(HuffManEncoding, fullEncodeDecodeAllLower) {
    namespace fs = std::filesystem;
    const fs::path filePath = fs::path(__FILE__).parent_path();
    const fs::path testFile = fs::path(filePath / "encodeSimpleDecodeTest.txt");
    const fs::path testFileDat = fs::path(filePath / "encodeSimpleDecodeTest.dat");
    std::ofstream outFile(testFile.string());
    std::string text = "thisisasligghtlylonger";
    outFile << text;
    outFile.close();
    fs::path outputPath = fs::path(filePath / "simpleOutPutTest.txt");
    HuffManEncoding::encode(text, testFileDat.string());
    HuffManEncoding::decode(testFileDat.string(), outputPath.string());
    std::ifstream original(testFile.string());
    std::ifstream decoded(outputPath.string());
    std::string lineOG;
    std::string lineDecoded;
    while (std::getline(original, lineOG)) {
        std::getline(decoded, lineDecoded);
        ASSERT_EQ(lineDecoded, lineOG);
    }
    original.close();
    decoded.close();


    fs::remove(testFile.string());
    fs::remove(outputPath.string());
    fs::remove(testFileDat.string());
}

// full huffmanencode and decode text on short file
TEST(HuffManEncoding, fullSimiple) {
    namespace fs = std::filesystem;
    const fs::path filePath = fs::path(__FILE__).parent_path();
    const fs::path testFile = fs::path(filePath / "encodeSimpleDecodeTest.txt");
    const fs::path testFileDat = fs::path(filePath / "encodeSimpleDecodeTest.dat");
    std::ofstream outFile(testFile.string());
    std::string text = "This will be the text i am trying to encode. It contains a few capitals a few word's and basic "
                       "grammer, this file will not be too long. Hopefully we get some decent compression but more importantly "
                       "it decodes correctly.";
    outFile << text;
    outFile.close();
    fs::path outputPath = fs::path(filePath / "simpleOutPutTest.txt");
    HuffManEncoding::encode(text, testFileDat.string());
    HuffManEncoding::decode(testFileDat.string(), outputPath.string());
    std::ifstream original(testFile.string());
    std::ifstream decoded(outputPath.string());
    std::string lineOG;
    std::string lineDecoded;
    while (std::getline(original, lineOG)) {
        std::getline(decoded, lineDecoded);
        ASSERT_EQ(lineDecoded, lineOG);
    }
    original.close();
    decoded.close();

    fs::remove(testFile.string());
    fs::remove(outputPath.string());
    fs::remove(testFileDat.string());
}

TEST(HuffManEncoding, thisFile) {
    namespace fs = std::filesystem;
    const fs::path filePath = fs::path(__FILE__).parent_path();
    const fs::path thisFile = fs::path(filePath / "HuffMan_tests.cpp");
    const fs::path testFileDat = fs::path(filePath / "thisFile.dat");
    fs::path outputPath = fs::path(filePath / "simpleOutPutTest.cpp");
    std::ifstream original(thisFile.string(), std::ios::binary);
    std::ostringstream buffer;
    buffer << original.rdbuf();
    original.close();

    HuffManEncoding::encode(buffer.str(), testFileDat.string());
    HuffManEncoding::decode(testFileDat.string(), outputPath.string());
    std::ifstream og(thisFile.string());
    std::ifstream decoded(outputPath.string());
    std::string lineOG;
    std::string lineDecoded;
    while (std::getline(og, lineOG)) {
        std::getline(decoded, lineDecoded);
        ASSERT_EQ(lineDecoded, lineOG);
    }
    original.close();
    decoded.close();

    fs::remove(outputPath.string());
    fs::remove(testFileDat.string());
}



