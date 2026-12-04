//
// Created by Cameron Taylor on 26/11/2026.
//

#ifndef GITCLONE_HUFFMANENCODING_H
#define GITCLONE_HUFFMANENCODING_H
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>
#include "HuffManNodeComparisons.h"
#include "./HuffManNode.h"

#include "../../../../lib/googletest/googletest/include/gtest/gtest_prod.h"

class HuffManEncoding {
public:
    static void decode(const std::string& inPath,const std::string& outPath);
    static void encode(std::string text, const std::string& path);


    using HuffManPriorityQueue = std::priority_queue<HuffManNodePtr, std::vector<HuffManNodePtr>, HuffManNodeComparisons>;
    using HuffManCodeWord = std::pair<uint32_t, uint8_t>;
    using HuffManCodeBook = std::unordered_map<char, HuffManCodeWord>;
    using HuffManQueuePair = std::pair<HuffManNodePtr, short>;

    struct HuffManEncodingPQCompare {
        bool operator()(const HuffManQueuePair& a, const HuffManQueuePair& b) const {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first->getChar() > b.first->getChar();
        }
    };
    using HuffManEncodingPQ =  std::priority_queue<HuffManQueuePair, std::vector<HuffManQueuePair>, HuffManEncodingPQCompare>;

private:

    static std::tuple<std::vector<char>, std::vector<int>, std::vector<int>, std::vector<int>> readHuffManConincalDecoder(
        std::ifstream &inFile);
    FRIEND_TEST(HuffmanEncoding, readHuffManConincalDecoder);
    FRIEND_TEST(HuffmanEncoding, readEmptyHuffManConincalDecoder);

    static void huffManHeaderConstruction(std::ofstream &outFile,
                                   const std::unordered_map<char, std::pair<uint32_t, uint8_t>> &codeBook,
                                   uint32_t totalChars);
    FRIEND_TEST(HuffManEncoding, HeaderConstruction);

    static HuffManCodeBook ConicalHuffManEncoding(HuffManEncodingPQ& pq);
    FRIEND_TEST(HuffmanEncoding, conincalConstruction);

    static HuffManCodeBook constructHuffManCodeBook(const HuffManNodePtr& head);
    FRIEND_TEST(HuffmanEncoding, constructHuffManCodeBook);

    static HuffManPriorityQueue get_frequencies(const std::unordered_map<char, int>& frequencies);
    FRIEND_TEST(HuffmanEncoding, getFrequencies);
    FRIEND_TEST(HuffmanEncoding, emptyFrequencies);

    static HuffManNodePtr constructHuffManTree(HuffManPriorityQueue &pq);
    FRIEND_TEST(HuffmanEncoding, constructHuffManTree1);
    FRIEND_TEST(HuffmanEncoding, constructHuffManTreeLeftChild0RC1);
    FRIEND_TEST(HuffmanEncoding, constructHuffManTreeEmpty);

    static std::unordered_map<char, int> count_frequencies(const std::string &text);
    FRIEND_TEST(HuffmanEncoding, getFrequencies);
    FRIEND_TEST(HuffmanEncoding, emptyFrequencies);

};


#endif //GITCLONE_HUFFMANENCODING_H
