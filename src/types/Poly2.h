#ifndef TYPES_POLY2_H
#define TYPES_POLY2_H
#include "Vec2.h"


// A 2D polygon of up to 16 points (0062bc00).
struct Poly2 {
    int count;                                  // +0x00
    Vec2 pts[16];                               // +0x04
    const Vec2 &Pt(int i) const { return pts[i % count]; }
};

#endif
