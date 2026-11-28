//
// Created by Cameron Taylor on 26/11/2026.
//
#include <memory>
#include <queue>
#include <gtest/gtest.h>
#include "../../src/helper_lib/Compression/HuffMan/HuffManEncoding.h"
#include "../../../../src/helper_lib/Compression/LZ77.h"
using HuffManPriorityQueue = std::priority_queue<HuffManNodePtr, std::vector<HuffManNodePtr>, HuffManNodeComparisons>;

// Test frequency counts being pulled out of PQ for string "This is a tests @@#$><"
TEST(HuffmanEncoding, getFrequencies) {
    std::string testStr = "This is a test @@#$><";
    HuffManPriorityQueue pq = HuffManEncoding::get_frequencies(testStr);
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
    ASSERT_TRUE(HuffManEncoding::get_frequencies("").empty());
}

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

TEST(HuffmanEncoding, constructHuffManTreeEmpty) {
    HuffManPriorityQueue pq;
    ASSERT_EQ(HuffManEncoding::constructHuffManTree(pq), nullptr);
}