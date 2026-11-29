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
