//
// Created by Cameron Taylor on 26/11/2026.
//

#include "./HuffManNode.h"

#include "HuffManNodeComparisons.h"

HuffManNode::HuffManNode(int val, char ch) : val(val), ch(ch), left(nullptr), right(nullptr) {}


void HuffManNode::setBit(bool bit) {
    this->bit = bit;
};

void HuffManNode::setLeftChild(HuffManNodePtr child) {
    this->left = std::move(child);
};

void HuffManNode::setRightChild(HuffManNodePtr child) {
    this->right = std::move(child);
};

bool HuffManNode::getBit() const {
    return this->bit;
};

char HuffManNode::getChar() const {
    return this->ch;
};

int HuffManNode::getVal() const {
    return this->val;
};

HuffManNodePtr HuffManNode::getLeftChild() const {
    return left;
};

HuffManNodePtr HuffManNode::getRightChild() const {
    return right;
};



