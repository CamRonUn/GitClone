//
// Created by Cameron Taylor on 26/11/2026.
//

#include "./HuffManNode.h"

HuffManNode::HuffManNode(int val, char8_t ch) : val(val), ch(ch), left(nullptr), right(nullptr) {}


void HuffManNode::setBit(bool bit) {
    this->bit = bit;
};

void HuffManNode::setLeftChild(std::unique_ptr<HuffManNode> child) {
    this->left = std::move(child);
};

void HuffManNode::setRightChild(std::unique_ptr<HuffManNode> child) {
    this->right = std::move(child);
};

bool HuffManNode::getBit() const {
    return this->bit;
};

char8_t HuffManNode::getChar() const {
    return this->ch;
};

int HuffManNode::getVal() const {
    return this->val;
};

HuffManNode* HuffManNode::getLeftChild() const {
    return left.get();
};

HuffManNode* HuffManNode::getRightChild() const {
    return right.get();
};



