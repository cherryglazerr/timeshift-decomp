#ifndef TYPES_FRAMEOWNER_H
#define TYPES_FRAMEOWNER_H
#include "FrameState.h"
#include "Vec3.h"

// The object 0093ab00 initialises (name unknown; no vtable seen).
struct FrameOwner {
    int unk_00[23];                             // +0x00 unknown
    unsigned int flags;                         // +0x5c (0093ab00 sets 0x6008)
    int unk_60[2];                              // +0x60 unknown
    Vec3 unk_68;                                // +0x68 (g_baseDir)
    int unk_74[51];                             // +0x74 unknown
    FrameState state;                           // +0x140
    void InitState();                           // 0093ab00 (placeholder name)
};

#endif
