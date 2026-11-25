#ifndef TYPES_VIDPASS_FLAGS_H
#define TYPES_VIDPASS_FLAGS_H

// vidPASS_STATE::flags (+0x1c), 16 bits. Changed through the inline Set / Clear helpers:
// the game does one read-modify-write per call (d3dPASS_DISTORTION::vf12), while |= / &=
// written on a plain member get merged by cl into one load/and/or/store.
struct vidPASS_FLAGS {
    unsigned short bits;                        // +0x00
    void Set(unsigned short mask) { bits |= mask; }
    void Clear(unsigned short mask) { bits &= ~mask; }
};

#endif
