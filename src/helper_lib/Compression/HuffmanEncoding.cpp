//
// Created by Cameron Taylor on 26/11/2026.
//
#include <iostream>
#include "HuffmanEncoding.h"
#include <unordered_map>
#include <vector>
#include <utility>
#include <functional>
#include <queue>

using FreqPair = std::pair<int, char>;
using PriorityQueue = std::priority_queue<FreqPair, std::vector<FreqPair>, std::greater<FreqPair>>;

std::string HuffmanEncoding::encode(std::string text) {
    return "test";
}

/**
 * gives PQ of character frequencies in text
 *
 * @param text text to be analyzed
 * @return Priority Queue of pairs<freq (int), char>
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
        result.push(FreqPair(freq, ch));
    }

    return result;
}