#ifndef TYPES_INDEXOWNER_H
#define TYPES_INDEXOWNER_H
#include "IntArray.h"


// 00910120
struct IndexOwner {
    int unk_00[16];
    IntArray indices;                           // +0x40
    int AddEmpty();
};

#endif
