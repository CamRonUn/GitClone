//
// Created by Cameron Taylor on 26/11/2026.
//
#include <iostream>
#include "./HuffManEncoding.h"
#include <unordered_map>
#include <vector>
#include <utility>
#include <functional>
#include <queue>
#include "./HuffManNode.h"
#include "./HuffManNodeComparisons.h"


/**
 *
 * @param text text to be encoded
 * @return a
 */
std::vector<char8_t> HuffManEncoding::encode(std::string text) {

    HuffManPriorityQueue counts = get_frequencies(text);

    HuffManNodePtr head = constructHuffManTree(counts);

    return std::vector<char8_t>(text.begin(), text.end());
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
 * @param text text to be analyzed
 * @return Priority Queue of huffman nodes (freq, char)
 */
HuffManEncoding::HuffManPriorityQueue HuffManEncoding::get_frequencies(const std::string& text) {
    //count frequencies;
    std::unordered_map<char, int> frequencies;
    for (int i = 0; i < text.length(); i++) {
        frequencies[text.at(i)]++;
    }

    HuffManPriorityQueue result;

    // add frequencies into a PQ
    for (const auto& [ch, freq] : frequencies) {
        result.push(std::make_shared<HuffManNode>(HuffManNode(freq, ch)));
    }

    return result;
}