#ifndef TYPES_GEN_00D1E5D8ELEM_H
#define TYPES_GEN_00D1E5D8ELEM_H
#include "Vec3.h"
#include "Mat4.h"

// One 100-byte element of Gen_00d1e5d8 (+0x30; slot 28 00922f90, WriteFrame's caller).
// Placeholder name.
struct Gen_00d1e5d8Elem {
    int unk_00[3];                              // +0x00 unknown
    Vec3 unk_0c;                                // +0x0c
    Vec3 unk_18;                                // +0x18
    Mat4 frame;                                 // +0x24
};

#endif
