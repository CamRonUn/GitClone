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

using PriorityQueue = std::priority_queue<HuffManNode, std::vector<HuffManNode>, HuffManNodeComparisons>;

/**
 *
 * @param text text to be encoded
 * @return a
 */
std::vector<char8_t> HuffmanEncoding::encode(std::string text) {

    PriorityQueue counts = get_frequencies(text);


    return std::vector<char8_t>(text.begin(), text.end());
}

/**
 * gives PQ of character frequencies in text
 *
 * @param text text to be analyzed
 * @return Priority Queue of huffman nodes (freq, char)
 */
PriorityQueue HuffmanEncoding::get_frequencies(const std::string& text) {
    //count frequencies;
    std::unordered_map<char, int> frequencies;
    for (int i = 0; i < text.length(); i++) {
        frequencies[text.at(i)]++;
    }

    PriorityQueue result;

    // add frequencies into a PQ
    for (const auto& [ch, freq] : frequencies) {
        result.push(HuffManNode(freq, ch));
    }

    return result;
}