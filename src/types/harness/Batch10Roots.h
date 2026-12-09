#ifndef TYPES_HARNESS_BATCH10ROOTS_H
#define TYPES_HARNESS_BATCH10ROOTS_H
#include "../inpINPUT.h"
#include "../cfg_CFG_MNG.h"
#include "../cfg_USER.h"

// Harness only (src/ltcg/batch10_gl.cpp): concrete classes for the abstract bases, so
// that their vtables and deleting destructors are built. Slot bodies are in
// src/ltcg/nogl/batch10_stubs.cpp.
struct inpINPUT_ROOT : inpINPUT {
    virtual int vf11(float a, float b, int c);
};

struct CFG_MNG_ROOT : cfg::CFG_MNG {
    virtual int vf00();
    virtual int vf01();
    virtual int vf02();
};

struct USER_ROOT : cfg::USER {
    virtual int vf01();
};

#endif
