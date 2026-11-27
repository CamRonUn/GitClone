//
// Created by Cameron Taylor on 27/11/2026.
//

#ifndef GITCLONE_HUFFMANNODECOMPARISONS_H
#define GITCLONE_HUFFMANNODECOMPARISONS_H
#include "HuffManNode.h"

struct HuffManNodeComparisons {
    bool operator()(const HuffManNode& a, const HuffManNode& b) const {
        return a.getVal() > b.getVal();}
};


#endif //GITCLONE_HUFFMANNODECOMPARISONS_H
