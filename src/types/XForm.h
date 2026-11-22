#ifndef TYPES_XFORM_H
#define TYPES_XFORM_H
#include "PointList.h"


// A 4x4 transform applied to point lists (0061d6b0).
struct XForm {
    float m[4][4];
    void Apply(const PointList *src, PointList *dst) const;
};

#endif
