//
// Created by Cameron Taylor on 26/11/2026.
//
#include <iostream>
#include "./HuffmanEncoding.h"
#include <unordered_map>
#include <vector>
#include <utility>
#include <functional>
#include <queue>
#include "./HuffManNode.h"
#include "./HuffManNodeComparisons.h"

using HuffManPriorityQueue = std::priority_queue<HuffManNodePtr, std::vector<HuffManNodePtr>, HuffManNodeComparisons>;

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
HuffManPriorityQueue HuffManEncoding::get_frequencies(const std::string& text) {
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