#ifndef TYPES_POINTLIST_H
#define TYPES_POINTLIST_H
#include "Vec3.h"


// A counted list of up to 16 points (0061d6b0).
struct PointList {
    int count;                                  // +0x00
    Vec3 pts[16];                               // +0x04
};

#endif
