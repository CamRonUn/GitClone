//
// Created by Cameron Taylor on 26/11/2026.
//

#ifndef GITCLONE_HUFFMANNODES_H
#define GITCLONE_HUFFMANNODES_H
#include <memory>

/**
 * Node class built for huffman trees
 * val is the total freq on current node + child nodes
 * left nodes should be set to 0 right nodes should be set to 1 once tree is built
 */
class HuffManNode {
    public:
    using HuffManNodePtr = std::shared_ptr<HuffManNode>;
    HuffManNode(int val, char ch) ;

    void setBit(bool);
    void setLeftChild(HuffManNodePtr child);
    void setRightChild(HuffManNodePtr child);

    bool getBit() const;
    char getChar() const;
    int getVal() const;

    HuffManNodePtr getLeftChild() const;
    HuffManNodePtr getRightChild() const;

    private:
    int val;
    char ch;
    bool bit = false;
    HuffManNodePtr left;
    HuffManNodePtr right;
};


#endif //GITCLONE_HUFFMANNODES_H
