#ifndef TYPES_FRAME_H
#define TYPES_FRAME_H
#include "Vec3.h"


// An orientation frame (0062a420).
struct Frame {
    int unk_00;
    int unk_04;
    Vec3 pos;                                   // +0x08
    Vec3 fwd;                                   // +0x14
    Vec3 up;                                    // +0x20
    Vec3 right;                                 // +0x2c
    float t0, t1, t2;                           // +0x38
    void Set(const Vec3 &f, const Vec3 &u, const Vec3 *r);
};

#endif
