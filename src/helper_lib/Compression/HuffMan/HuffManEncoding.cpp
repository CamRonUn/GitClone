//
// Created by Cameron Taylor on 26/11/2026.
//
#include "./HuffManEncoding.h"
#include <unordered_map>
#include <vector>
#include <utility>
#include <functional>
#include <queue>
#include <fstream>
#include "./HuffManNode.h"
#include "./HuffManNodeComparisons.h"

void HuffManEncoding::decode(const std::string& inPath,const std::string& outPath) {
    std::ifstream inFile(inPath, std::ios::binary);
    if (!inFile.is_open()) {
        throw std::runtime_error("Error opening file");
    }

    std::ofstream outFile(outPath);
    if (!outFile.is_open()) {
        throw std::runtime_error("Error opening file");
    }

    uint32_t totalChars;
    inFile.read(reinterpret_cast<char *>(&totalChars), sizeof(totalChars));

    const auto decoderTuple = readHuffManConincalDecoder(inFile);
    const auto symbols = std::get<0>(decoderTuple);
    const auto firstSymbolOfLength = std::get<1>(decoderTuple);
    const auto firstCodeWordOfLength = std::get<2>(decoderTuple);
    const auto codeWordsOfLength = std::get<3>(decoderTuple);

    int64_t readingBuffer;
    int8_t readingBufferRemaining = 0;
    uint64_t currentWord = 0;
    uint8_t currentLength = 0;
    bool charFound = false;

    while (totalChars > 0) {
        while (charFound == false) {
            if (readingBufferRemaining == 0) {
                inFile.read(reinterpret_cast<char*>(&readingBuffer), sizeof(readingBuffer));
                readingBufferRemaining = 64;
            }
            currentWord |= (readingBuffer & 0x8000000000000000ULL) >> 63;
            currentLength++;
            if (codeWordsOfLength[currentLength] > 0) {
                int upperBound =  firstCodeWordOfLength[currentLength] + codeWordsOfLength[currentLength];
                if (upperBound > 0 && currentWord < upperBound) {
                    uint32_t symbolIndex = firstSymbolOfLength[currentLength] + (currentWord - firstCodeWordOfLength[currentLength]);
                    outFile.put(symbols[symbolIndex]);
                    charFound = true;
                }
            }

            //get ready for next bit
            readingBuffer = readingBuffer << 1;
            readingBufferRemaining -= 1;
            currentWord <<= 1;
        }

        //reset for next char
        currentLength = 0;
        currentWord = 0;
        charFound = false;
        totalChars--;
    }

    outFile.close();
    inFile.close();
}


/**
 * create a huffman encoding to path (.dat file)
 * first 32 bits = file length
 * second 32 bits = n = number of code word pairs
 * list of n 8 bit chars with 8 bit to represent length of codeword (sorted)
 * followed by file
 *
 * @param text text to be encoded
 * @param path file path to write to
 */
void HuffManEncoding::encode(std::string text, const std::string& path) {

    const std::unordered_map<char, int> frequencies = count_frequencies(text);
    HuffManPriorityQueue counts = get_frequencies(frequencies);

    const HuffManNodePtr head = constructHuffManTree(counts);

    HuffManCodeBook codeBook = constructHuffManCodeBook(head);

    uint32_t totalChars = 0;
    for (const auto [ch, freq] : frequencies) {
        totalChars += freq;
    }

    std::ofstream outFile(path, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) {
        throw std::runtime_error("Error opening file");
    }

    huffManHeaderConstruction(outFile, codeBook, totalChars);

    uint64_t buffer = 0;
    uint8_t bufferSize = 0;
    for (int i = 0; i < text.size(); i++) {
        HuffManCodeWord codeWord = codeBook[text[i]];
        uint8_t currentLength = codeWord.second;
        uint32_t word = codeWord.first;
        while (currentLength > 0) {
            if (bufferSize + currentLength >= 64) {
                uint8_t bufferRemaining = 64 - bufferSize;
                buffer = (buffer << bufferRemaining) | (word >> (currentLength - bufferRemaining));
                outFile.write(reinterpret_cast<const char *>(&buffer), sizeof(buffer));
                word = word << (32 - currentLength + bufferRemaining);
                word = word >> (32 - currentLength + bufferRemaining);
                currentLength -= currentLength - bufferRemaining;
                bufferSize = 0;
                buffer = 0;
            } else {
                bufferSize += currentLength;
                buffer = (buffer << currentLength) | word;
                currentLength = 0;
            }
        }
    }
    buffer = buffer << (64 - bufferSize);
    outFile.write(reinterpret_cast<const char *>(&buffer), sizeof(buffer));

    outFile.close();
}


/**
 * produce a tuple containg the vectors needed to decode connical huffman from the header of the huffman File
 *
 * @param inFile the file being read / decoded
 * @param numberOfPairs the number of codeword pairs to read (char, length)
 * @return tuple of vectors for vector<char> symbols the symbols in conical ordering, vector<int> first symbol of length
 * l's position in symbols vector, vector<int> first code word of length l, vector<int> codeWordsOfLength[l] = number of
 * code words of length l.
 *
 */
std::tuple<std::vector<char>, std::vector<int>, std::vector<int>, std::vector<int>>
            HuffManEncoding::readHuffManConincalDecoder(std::ifstream &inFile) {

    uint32_t totalPairs = 0;
    bool noFile = false;
    inFile.read(reinterpret_cast<char *>(&totalPairs), sizeof(totalPairs));
    if (totalPairs < 0 || inFile.eof()) {noFile = true;}

    std::vector<char> symbols;
    std::vector<int> codeWordsOfLength(256,-1);
    std::vector<int> firstSymbolOfLength(256, -1);
    std::vector<int> firstCodeWordOfLength(256, -1);

    if (noFile) {return {symbols, firstSymbolOfLength, firstCodeWordOfLength, codeWordsOfLength};}

    char symbol;
    uint8_t codeWordLength;
    uint32_t codeWord = 0;
    uint8_t previousCodeWordLength;

    //peek for first code word Length
    const std::streampos startOfDictionary = inFile.tellg();
    inFile.read(&symbol, sizeof(char));
    inFile.read(reinterpret_cast<char *>(&previousCodeWordLength), sizeof(uint8_t));
    inFile.clear();
    inFile.seekg(startOfDictionary);

    bool first = true;
    while (totalPairs > 0) {
        inFile.read(&symbol, sizeof(char));
        inFile.read(reinterpret_cast<char *>(&codeWordLength), sizeof(uint8_t));
        uint8_t diffInLen = codeWordLength - previousCodeWordLength;
        codeWord <<= diffInLen;

        if (codeWordsOfLength[codeWordLength] == -1) {codeWordsOfLength[codeWordLength] = 0;};
        codeWordsOfLength[codeWordLength]++;
        symbols.push_back(symbol);

        if (diffInLen > 0 || first) {
            firstSymbolOfLength[codeWordLength] = symbols.size() - 1;
            firstCodeWordOfLength[codeWordLength] = static_cast<int>(codeWord);
            if (first) {first = false;};
        }

        previousCodeWordLength = codeWordLength;
        codeWord++;
        totalPairs--;
    }

    return {symbols, firstSymbolOfLength, firstCodeWordOfLength, codeWordsOfLength};
}

/**
 *  writes huffman header directly too outFile
 *  first 32 bits = file length
 * second 32 bits = n = number of code word pairs
 * list of n 8 bit chars with 8 bit to represent length of codeword (sorted)
 *
 * @param outFile .dat file to write too
 * @param codeBook unordered_map of all codeWords
 * @param totalChars uint32_t numbers of chars in original text
 */
void HuffManEncoding::huffManHeaderConstruction(std::ofstream& outFile,
                                                const HuffManCodeBook& codeBook, const uint32_t totalChars) {

    outFile.write(reinterpret_cast<const char *>(&totalChars), sizeof(uint32_t));
    const uint32_t codeBookSize = codeBook.size();
    outFile.write(reinterpret_cast<const char *>(&codeBookSize), sizeof(uint32_t));

    struct HeapSortCompare {
        bool operator()(const std::pair<char, HuffManCodeWord> &a, const std::pair<char, HuffManCodeWord> &b) const {
            if (a.second.second != b.second.second) {
                return a.second.second > b.second.second;
            }
            return static_cast<unsigned char>(a.first) > static_cast<unsigned char>(b.first);
        }
    };

    std::priority_queue<std::pair<char, HuffManCodeWord>, std::vector<std::pair<char, HuffManCodeWord>>,
                HeapSortCompare> heap;
    for (auto [ch, codeWordPair] : codeBook) {
        heap.push((std::pair<char, HuffManCodeWord>(ch, codeWordPair)));
    }
    while (!heap.empty()) {
        std::pair<char, HuffManCodeWord> hPair = heap.top();
        auto c = (hPair.first);
        outFile.write(&c, sizeof(c));
        outFile.write(reinterpret_cast<const char *>(&hPair.second.second), sizeof(hPair.second.second));
        heap.pop();
    }
}

/**
 * takes the head of the huffman tree and returns the huffman codebook (unordered map)
 * dependent on HuffManEncoding::ConicalHuffManEncoding
 *
 * @param head huffman node of huffman tree
 * @return unordered map where key is char and value conincal huffman encoding
 */
HuffManEncoding::HuffManCodeBook HuffManEncoding::constructHuffManCodeBook(const HuffManNodePtr& head) {
    HuffManCodeBook result;
    HuffManEncodingPQ pq;

    if (head == nullptr) {
        return result;
    }

    if (head->getChar() != '\0') {
        result[head->getChar()] = HuffManCodeWord(0, 1);
        return result;
    }

    std::queue<HuffManQueuePair> nodes;
    HuffManQueuePair node = HuffManQueuePair(head, 0);
    nodes.push(node);
    //DFS if find leaf node add the character to codebook
    while (!nodes.empty()) {
        node = nodes.front();
        const HuffManNodePtr huffManNode = node.first;
        const short wordLength = node.second;
        nodes.pop();

        if (huffManNode->getLeftChild() != nullptr) {
            HuffManQueuePair leftPair = HuffManQueuePair(huffManNode->getLeftChild(), wordLength + 1);
            nodes.push(leftPair);
        } else {
            pq.push(node);
        }
        if (huffManNode->getRightChild() != nullptr) {
            HuffManQueuePair rightPair = HuffManQueuePair(huffManNode->getRightChild(), wordLength + 1);
            nodes.push(rightPair);
        }
    }

    result = ConicalHuffManEncoding(pq);
    return result;
}

/**
 * take the huffman encoding PQ and produced unordered map of conical huffman codes.
 *
 * @param pq HuffManEncoding::HuffManEncoding pq, containg the character and the length of code word.
 * @return code book of huffman conical codes
 */
HuffManEncoding::HuffManCodeBook HuffManEncoding::ConicalHuffManEncoding(HuffManEncodingPQ& pq) {
    HuffManCodeBook result;
    short currentLength = pq.top().second;
    uint32_t word = 0;
    result[pq.top().first->getChar()] = HuffManCodeWord(word, currentLength);
    pq.pop();

    while (!pq.empty()) {
        const short len = pq.top().second;
        char ch = pq.top().first->getChar();
        if (len != currentLength) {
            const short diff = len - currentLength;
            word = (word + 1) << diff;
        } else {
            word+= 1;
        }
        currentLength = len;
        result[ch] = HuffManCodeWord(word, currentLength);
        pq.pop();
    }

    return result;

}


/**
 * processes unprocessed PQ of huffman leaf nodes into a huffman tree
 * left child of Huffman node is a 0 (false) right child is 1 (true)
 *
 * @param pq unprocessed PQ of huffman nodes with no children and valid chars
 * @return pointer to head of huffman tree if getChar() == '\0' => internal node else leaf node
 */
HuffManNodePtr HuffManEncoding::constructHuffManTree(HuffManPriorityQueue &pq) {
    if (pq.empty()) {
        return nullptr;
    }

    while (pq.size() > 1) {
        const HuffManNodePtr left = pq.top();
        pq.pop();
        const HuffManNodePtr right = pq.top();
        right->setBit(true);
        pq.pop();
        auto newNode = std::make_shared<HuffManNode>(
            HuffManNode(left->getVal() + right->getVal(), '\0'));
        newNode->setLeftChild(left);
        newNode->setRightChild(right);
        pq.push(newNode);
    }

    HuffManNodePtr result = pq.top();
    pq.pop();
    return result;
};

/**
 * gives PQ of character frequencies in text
 *
 * @param
 * @return Priority Queue of huffman nodes (freq, char)
 */
HuffManEncoding::HuffManPriorityQueue HuffManEncoding::get_frequencies(const std::unordered_map<char, int>& frequencies) {

    HuffManPriorityQueue result;

    // add frequencies into a PQ
    for (const auto& [ch, freq] : frequencies) {
        result.push(std::make_shared<HuffManNode>(HuffManNode(freq, ch)));
    }

    return result;
}


/**
 * count the occurrences of each char in text.
 *
 * @param text text you want to count frequencies of
 * @return unordered map of char ant int where int is the frequency of char in text
 */
std::unordered_map<char, int> HuffManEncoding::count_frequencies(const std::string& text) {
    std::unordered_map<char, int> frequencies;
    for (int i = 0; i < text.length(); i++) {
        frequencies[text.at(i)]++;
    }

    return frequencies;
}



