#ifndef TYPES_POINTSINK_H
#define TYPES_POINTSINK_H
#include "Vec3.h"


// Receives transformed points (006228a0).
struct PointSink {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void AddPoints(const Vec3 *p, int n);   // vtable +0x14
};

#endif
