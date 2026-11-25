#ifndef TYPES_HARNESS_BATCH14ROOTS_H
#define TYPES_HARNESS_BATCH14ROOTS_H
#include "../m3dSPL.h"
#include "../cgmTANG_SPACE.h"

// Harness only (src/ltcg/batch14_gl.cpp): concrete classes for the abstract bases, so
// that their vtables and deleting destructors are built. Slot bodies are in
// src/ltcg/nogl/batch14_stubs.cpp.
struct m3dSPL_ROOT : m3dSPL {
    virtual void vf01(float t, int a, int b);
};

struct cgmTANG_SPACE_ROOT : cgmTANG_SPACE {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
};

#endif
