#ifndef TYPES_BUFPOOL_H
#define TYPES_BUFPOOL_H
#include "ApArray.h"

// An object keeping four spare byte buffers at +0x18 (0099fc60; callers 0099fe00, 0099fef0,
// 009a0660). Placeholder name.
struct BufPool {
    int unk_00[6];                              // +0x00 unknown
    ApArray<unsigned char> spare[4];            // +0x18
    // Resize b to n bytes; when it is too small, first swap in the spare buffer whose capacity
    // fits n most closely (0099fc60, placeholder name).
    void Take(ApArray<unsigned char> *b, int n);
};

#endif
