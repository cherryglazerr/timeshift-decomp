#ifndef TYPES_HEADINGTARGET_H
#define TYPES_HEADINGTARGET_H
#include "../vpad.h"
#include "Mat4.h"
#include "Vec3.h"


struct HeadingTarget {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4) VPAD1(a5)
    virtual void GetTransform(Mat4 *m);         // +0x18
    VPAD1(b7) VPAD1(b8) VPAD1(b9) VPAD1(c0) VPAD1(c1)
    virtual void SetDirection(const Vec3 *d);   // +0x30
};

#endif
