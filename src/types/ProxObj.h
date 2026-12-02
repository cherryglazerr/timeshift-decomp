#ifndef TYPES_PROXOBJ_H
#define TYPES_PROXOBJ_H
#include "../vpad.h"
#include "Vec3.h"

// The object Gen_00dad958::vf11 tests (class unknown). Placeholder name; only the slots used.
struct ProxObj {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4) VPAD1(a5) VPAD1(a6) VPAD1(a7) VPAD1(a8)
    virtual void GetPosition(Vec3 *out);        // slot 9
    VPAD1(b10) VPAD1(b11) VPAD1(b12) VPAD1(b13)
    virtual float GetRadius();                  // slot 14 (halved by vf11)
};

#endif
