#ifndef TYPES_PACKEDRECPOS_H
#define TYPES_PACKEDRECPOS_H
#include "Vec3.h"

// The part of PackedRec at +0x0c: an int and a Vec3, read through one pointer (009539e0
// addresses the Vec3 as that pointer + 4). Placeholder name.
struct PackedRecPos {
    int unk_00;                                 // +0x00
    Vec3 unk_04;                                // +0x04
};

#endif
