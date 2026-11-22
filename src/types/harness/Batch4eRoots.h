#ifndef TYPES_HARNESS_BATCH4EROOTS_H
#define TYPES_HARNESS_BATCH4EROOTS_H
#include "../Mat4.h"
#include "../XForm.h"
#include "../Segment.h"


// LTCG harness root for src/ltcg/batch4e.cpp (not a game type).
struct Batch4eRoots {
    float v;
    float r;
    Mat4 m;
    XForm xf;
    PointList a, b;
    Segment seg;
    Vec3 p;
    int hit;
    void Go();
};

#endif
