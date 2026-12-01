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
#include <fstream>
#include "./HuffManNode.h"
#include "./HuffManNodeComparisons.h"


/**
 * create a huffman encoding to path (.dat file)
 * first 32 bits = file length
 * second 32 bits = n = number of code word pairs
 * list of n 8 bit chars with 8 bit to represent length of codeword (sorted)
 * followed by file
 *
 * @param text text to be encoded
 * @param path file path to write to
 */
void HuffManEncoding::encode(std::string text, const std::string& path) {

    const std::unordered_map<char, int> frequencies = count_frequencies(text);
    HuffManPriorityQueue counts = get_frequencies(frequencies);

    const HuffManNodePtr head = constructHuffManTree(counts);

    HuffManCodeBook codeBook = constructHuffManCodeBook(head);

    uint32_t totalChars = 0;
    for (const auto [ch, freq] : frequencies) {
        totalChars += freq;
    }

    std::ofstream outFile(path, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) {
        throw std::runtime_error("Error opening file");
    }

    huffManHeaderConstruction(outFile, codeBook, totalChars);

    uint64_t buffer = 0;
    uint8_t bufferSize = 0;
    for (int i = 0; i < text.size(); i++) {
        HuffManCodeWord codeWord = codeBook[text[i]];
        uint8_t currentLength = codeWord.second;
        uint32_t word = codeWord.first;
        while (currentLength > 0) {
            if (bufferSize + currentLength >= 64) {
                uint8_t bufferRemaining = 64 - bufferSize;
                buffer = (buffer << bufferRemaining) | (word >> (currentLength - bufferRemaining));
                outFile.write(reinterpret_cast<const char *>(&buffer), sizeof(buffer));
                word = word << (32 - currentLength + bufferRemaining);
                word = word >> (32 - currentLength + bufferRemaining);
                currentLength -= currentLength - bufferRemaining;
                bufferSize = 0;
                buffer = 0;
            } else {
                bufferSize += currentLength;
                buffer = (buffer << currentLength) | word;
                currentLength = 0;
            }
        }
    }
    buffer = buffer << (64 - bufferSize);
    outFile.write(reinterpret_cast<const char *>(&buffer), sizeof(buffer));

    outFile.close();
}

/**
 *  writes huffman header directly too outFile
 *  first 32 bits = file length
 * second 32 bits = n = number of code word pairs
 * list of n 8 bit chars with 8 bit to represent length of codeword (sorted)
 *
 * @param outFile .dat file to write too
 * @param codeBook unordered_map of all codeWords
 * @param totalChars uint32_t numbers of chars in original text
 */
void HuffManEncoding::huffManHeaderConstruction(std::ofstream& outFile,
                                                const HuffManCodeBook& codeBook, const uint32_t totalChars) {

    outFile.write(reinterpret_cast<const char *>(&totalChars), sizeof(uint32_t));
    const uint32_t codeBookSize = codeBook.size();
    outFile.write(reinterpret_cast<const char *>(&codeBookSize), sizeof(uint32_t));

    struct HeapSortCompare {
        bool operator()(const std::pair<char, HuffManCodeWord> &a, const std::pair<char, HuffManCodeWord> &b) const {
            if (a.second.second != b.second.second) {
                return a.second.second > b.second.second;
            }
            return static_cast<unsigned char>(a.first) > static_cast<unsigned char>(b.first);
        }
    };

    std::priority_queue<std::pair<char, HuffManCodeWord>, std::vector<std::pair<char, HuffManCodeWord>>,
                HeapSortCompare> heap;
    for (auto [ch, codeWordPair] : codeBook) {
        heap.push((std::pair<char, HuffManCodeWord>(ch, codeWordPair)));
    }
    while (!heap.empty()) {
        std::pair<char, HuffManCodeWord> hPair = heap.top();
        auto c = (hPair.first);
        outFile.write(&c, sizeof(c));
        outFile.write(reinterpret_cast<const char *>(&hPair.second.second), sizeof(hPair.second.second));
        heap.pop();
    }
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
 * @param
 * @return Priority Queue of huffman nodes (freq, char)
 */
HuffManEncoding::HuffManPriorityQueue HuffManEncoding::get_frequencies(const std::unordered_map<char, int>& frequencies) {

    HuffManPriorityQueue result;

    // add frequencies into a PQ
    for (const auto& [ch, freq] : frequencies) {
        result.push(std::make_shared<HuffManNode>(HuffManNode(freq, ch)));
    }

    return result;
}

std::unordered_map<char, int> HuffManEncoding::count_frequencies(const std::string& text) {
    std::unordered_map<char, int> frequencies;
    for (int i = 0; i < text.length(); i++) {
        frequencies[text.at(i)]++;
    }

    return frequencies;
}



