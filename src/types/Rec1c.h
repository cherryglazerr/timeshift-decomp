#ifndef TYPES_REC1C_H
#define TYPES_REC1C_H
#include "ApStrHandle.h"

// A 28-byte record with a string at +0x14 (implicit operator= 00972730; swapped by
// Rec1cSorter::Swap 00972eb0). Placeholder name.
struct Rec1c {
    int unk_00[5];                              // +0x00 unknown
    ApStrHandle name;                           // +0x14
    int unk_18;                                 // +0x18
};

// The object 009766c0 passes as this to Swap (not read there). Placeholder name.
struct Rec1cSorter {
    void Swap(Rec1c *a, Rec1c *b);              // 00972eb0 (placeholder name)
};

#endif
