#ifndef TYPES_BOX_H
#define TYPES_BOX_H
#include "Vec3.h"
#include "Mat4.h"
#include "PointSink.h"


// An axis-aligned box (00620850, 006228a0, 0061fb80).
struct Box {
    int unk_00;
    int unk_04;
    Vec3 min;                                   // +0x08
    Vec3 max;                                   // +0x14
    void GetCorners(Vec3 *c) const;
    void EmitCorners(const Mat4 *m, PointSink *sink) const;
    float DistSq(const Vec3 &p) const;
};

#endif
