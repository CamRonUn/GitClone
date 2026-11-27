//
// Created by Cameron Taylor on 26/11/2026.
//

#ifndef GITCLONE_HUFFMANNODES_H
#define GITCLONE_HUFFMANNODES_H
#include <memory>

/**
 * Node class built for humman trees
 * val is the total freq on current node + child nodes
 */
class HuffManNode {
    public:
    HuffManNode(int val, char8_t ch) ;

    void setBit(bool);
    void setLeftChild(std::unique_ptr<HuffManNode> child);
    void setRightChild(std::unique_ptr<HuffManNode> child);

    bool getBit() const;
    char8_t getChar() const;
    int getVal() const;

    HuffManNode* getLeftChild() const;
    HuffManNode* getRightChild() const;

    private:
    int val;
    char8_t ch;
    bool bit = false;
    std::unique_ptr<HuffManNode> left;
    std::unique_ptr<HuffManNode> right;
};


#endif //GITCLONE_HUFFMANNODES_H
