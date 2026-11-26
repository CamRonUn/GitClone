//
// Created by Cameron Taylor on 26/11/2026.
//

#ifndef GITCLONE_HUFFMANENCODING_H
#define GITCLONE_HUFFMANENCODING_H
#include <utility>
#include <vector>

#include "../../../lib/googletest/googletest/include/gtest/gtest_prod.h"

class HuffmanEncoding {
public:
    static std::string encode(std::string text);

private:
    using FreqPair = std::pair<int, char>;
    using PriorityQueue = std::priority_queue<FreqPair, std::vector<FreqPair>, std::greater<FreqPair>>;

    static PriorityQueue get_frequencies(const std::string& text);
    FRIEND_TEST(HuffmanEncoding, getFrequencies);
    FRIEND_TEST(HuffmanEncoding, emptyFrequencies);
};


#endif //GITCLONE_HUFFMANENCODING_H
