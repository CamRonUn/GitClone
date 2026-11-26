//
// Created by Cameron Taylor on 26/11/2026.
//
#include <queue>
#include <gtest/gtest.h>
#include "../../../../src/helper_lib/Compression/HuffmanEncoding.h"
#include "../../../../src/helper_lib/Compression/LZ77.h"

using FreqPair = std::pair<int, char>;
using PriorityQueue = std::priority_queue<FreqPair, std::vector<FreqPair>, std::greater<FreqPair>>;

// Test frequency counts being pulled out of PQ for string "This is a tests @@#$><"
TEST(HuffmanEncoding, getFrequencies) {
    std::string testStr = "This is a test @@#$><";
    PriorityQueue pq = HuffmanEncoding::get_frequencies(testStr);
    int results[] = {1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 3, 4};
    int i = 0;
    while (!pq.empty()) {
        //std::cout << pq.top().first << " " << pq.top().second << std::endl;
        ASSERT_EQ(results[i], pq.top().first);
        i++;
        pq.pop();
    }
}

// Test empty string returns empty pq
TEST(HuffmanEncoding, emptyFrequencies) {
    ASSERT_TRUE(HuffmanEncoding::get_frequencies("").empty());
}
