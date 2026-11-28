//
// Created by Cameron Taylor on 27/11/2026.
//

#ifndef GITCLONE_HUFFMANNODECOMPARISONS_H
#define GITCLONE_HUFFMANNODECOMPARISONS_H
#include "HuffManNode.h"

using HuffManNodePtr = std::shared_ptr<HuffManNode>;
struct HuffManNodeComparisons {
    bool operator()(const HuffManNodePtr a, const HuffManNodePtr b) const {
        return a->getVal() > b->getVal();}
};


#endif //GITCLONE_HUFFMANNODECOMPARISONS_H
