#ifndef TYPES_HARNESS_CGMROOTS_H
#define TYPES_HARNESS_CGMROOTS_H
#include "../cgmSEARCH.h"

// Harness only (src/ltcg/cgm_search_gl.cpp): a concrete cgmSEARCH, so that the abstract
// base's vtable and deleting destructor are built. Compare is in
// src/ltcg/nogl/cgm_stubs.cpp.
struct cgmSEARCH_ROOT : cgmSEARCH {
    virtual int Compare(const void *rec, const void *key, float eps);
};

#endif
