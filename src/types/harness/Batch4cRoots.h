#ifndef TYPES_HARNESS_BATCH4CROOTS_H
#define TYPES_HARNESS_BATCH4CROOTS_H
#include "../Box.h"
#include "../Poly2.h"


// LTCG harness root for src/ltcg/batch4c.cpp (not a game type).
struct Batch4cRoots {
    Box box;
    Vec3 p;
    Vec3 pts[8];
    int n;
    Poly2 poly;
    float d;
    int r;
    void Go();
};

#endif
