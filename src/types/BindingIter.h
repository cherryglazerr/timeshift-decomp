#ifndef TYPES_BINDINGITER_H
#define TYPES_BINDINGITER_H
#include "BindingPair.h"
#include "KeyMaskArray.h"

// 009967e0: walks the bindings of an input map, either per-key button masks
// (flag 2) or a short list of pairs. sub and index are the iteration state.
struct BindingIter {
    unsigned char flags;                        // +0x00, bit 1: masks instead of the list
    unsigned char unk_01[3];
    KeyMaskArray keys;                          // +0x04
    int unk_0c;
    int listCount;                              // +0x10
    BindingPair list[15];                       // +0x14
    char sub;                                   // +0x50
    unsigned char unk_51;
    short index;                                // +0x52
    int Next(int *key, int *button);
};

#endif
