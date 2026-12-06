#ifndef TYPES_FRAMESTATE_H
#define TYPES_FRAMESTATE_H
#include "Block9.h"
#include "ColorF.h"
#include "Vec3.h"

// A 200-byte state built by 00939fc0 and assigned by value into FrameOwner (0093ab00), which
// then sets a few fields. Placeholder name.
struct FrameState {
    Block9 unk_00;                              // +0x00
    Block9 unk_24;                              // +0x24
    Block9 unk_48;                              // +0x48
    int unk_6c;                                 // +0x6c (FrameOwner sets 1)
    Vec3 unk_70;                                // +0x70 (g_frameOrigin; FrameOwner sets 100s)
    Vec3 unk_7c;                                // +0x7c (g_frameOrigin)
    ColorF unk_88;                              // +0x88 (FrameOwner sets white)
    ColorF unk_98;                              // +0x98
    Vec3 unk_a8;                                // +0xa8 (g_frameOrigin)
    ColorF unk_b4;                              // +0xb4 (FrameOwner sets 0.5 grey)
    int unk_c4;                                 // +0xc4 (not set by the constructor)
    FrameState();                               // 00939fc0
};

#endif
