#ifndef TYPES_SAVEBODY_H
#define TYPES_SAVEBODY_H
#include "Vec3.h"

// What SaveObj +0x08 points to: a position at +0x44 and a float at +0x68 (both written by
// SaveObj::Save 0098a9d0). Placeholder name.
struct SaveBody {
    int unk_00[17];                             // +0x00 unknown
    Vec3 unk_44;                                // +0x44
    int unk_50[6];                              // +0x50 unknown
    float unk_68;                               // +0x68
};

#endif
