//
// Created by Cameron Taylor on 26/11/2026.
//

#ifndef GITCLONE_HUFFMANENCODING_H
#define GITCLONE_HUFFMANENCODING_H
#include <unordered_map>
#include <utility>
#include <vector>
#include "HuffManNodeComparisons.h"
#include "./HuffManNode.h"

#include "../../../../lib/googletest/googletest/include/gtest/gtest_prod.h"

class HuffManEncoding {
public:
    static std::vector<char8_t> encode(std::string text);
    using HuffManPriorityQueue = std::priority_queue<HuffManNodePtr, std::vector<HuffManNodePtr>, HuffManNodeComparisons>;
    // char32_t is the bits and uint8_t is the number of unused bits little endian
    using HuffManCodeWord = std::pair<char32_t, uint8_t>;
    using HuffManCodeBook = std::unordered_map<char, HuffManNodePtr>;

private:

    static HuffManPriorityQueue get_frequencies(const std::string& text);
    FRIEND_TEST(HuffmanEncoding, getFrequencies);
    FRIEND_TEST(HuffmanEncoding, emptyFrequencies);

    static HuffManNodePtr constructHuffManTree(HuffManPriorityQueue &pq);
    FRIEND_TEST(HuffmanEncoding, constructHuffManTree1);
    FRIEND_TEST(HuffmanEncoding, constructHuffManTreeLeftChild0RC1);
    FRIEND_TEST(HuffmanEncoding, constructHuffManTreeEmpty);
};


#endif //GITCLONE_HUFFMANENCODING_H
