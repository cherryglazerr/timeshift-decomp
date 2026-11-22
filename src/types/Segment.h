#ifndef TYPES_SEGMENT_H
#define TYPES_SEGMENT_H
#include "Vec3.h"


// An object with two end points (00472f60).
struct Segment {
    int unk_00[21];
    float width;                                // +0x54
    float height;                               // +0x58
    Vec3 end;                                   // +0x5c
    Vec3 start;                                 // +0x68
    int Touches(const Vec3 &p) const;
};

#endif
