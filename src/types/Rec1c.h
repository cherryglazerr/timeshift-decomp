#ifndef TYPES_REC1C_H
#define TYPES_REC1C_H
#include "ApStrHandle.h"
#include "L.h"

// A 28-byte record with a string at +0x14 (implicit operator= 00972730; swapped by
// Rec1cSorter::Swap 00972eb0). Placeholder name.
struct Rec1c {
    L *mesh;                                    // +0x00 (its stream table is read by Rec1cSum)
    int stream;                                 // +0x04 stream index (Rec1cSum)
    int unk_08[3];                              // +0x08 unknown
    ApStrHandle name;                           // +0x14
    int unk_18;                                 // +0x18
};

// The object 009766c0 passes as this to Swap (not read there). Placeholder name.
struct Rec1cSorter {
    void Swap(Rec1c *a, Rec1c *b);              // 00972eb0 (placeholder name)
};

#endif
