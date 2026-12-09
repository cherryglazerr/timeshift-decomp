#ifndef TYPES_MATBLOCK_H
#define TYPES_MATBLOCK_H
#include "Mat4.h"

// A counted array of 64-byte matrices, saved by 009bbe40 as one block.
struct MatBlock {
    int unk_00[3];                              // +0x00
    int count;                                  // +0x0c
    Mat4 *mats;                                 // +0x10
};

#endif
