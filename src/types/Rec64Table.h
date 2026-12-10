#ifndef TYPES_REC64TABLE_H
#define TYPES_REC64TABLE_H
#include "Rec64Array.h"

// An object with a Rec64 array at +0x10 (Remap 00973f70 rebuilds it through an index map).
// Placeholder name.
struct Rec64Table {
    int unk_00[3];                              // +0x00 unknown
    int unk_0c;                                 // +0x0c (set to the new count by Remap)
    Rec64Array items;                           // +0x10
    void Remap(const short *map, int n);        // 00973f70 (placeholder name)
};

#endif
