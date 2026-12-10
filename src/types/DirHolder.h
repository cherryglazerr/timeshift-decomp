#ifndef TYPES_DIRHOLDER_H
#define TYPES_DIRHOLDER_H
#include "Vec3.h"
#include "DirFlags.h"

// An object with a flag word at +0x04 and a vector at +0x24 (SetDir 009a5750 clears flag bits
// 13-14 when the new vector's y is not about 0 and bit 13 was set). Placeholder name.
struct DirHolder {
    int unk_00;                                 // +0x00
    DirFlags flags;                             // +0x04
    int unk_08[7];                              // +0x08 unknown
    Vec3 dir;                                   // +0x24
    void SetDir(const Vec3 &v);                 // 009a5750 (placeholder name)
};

#endif
