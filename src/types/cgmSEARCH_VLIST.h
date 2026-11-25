#ifndef TYPES_CGMSEARCH_VLIST_H
#define TYPES_CGMSEARCH_VLIST_H
#include "cgmSEARCH.h"

// cgmSEARCH_VLIST (RTTI .?AVcgmSEARCH_VLIST@@, vtable 00dc8c18): records are float
// vectors, ordered by their projection on `axis` (dims components); keys closer than
// eps compare equal.
struct cgmSEARCH_VLIST : cgmSEARCH {
    virtual int Init(int count, int stride, char *data, int *order); // 008ef090
    virtual void Reset();                                         // 008ef230
    virtual int Compare(const void *rec, const void *key, float eps); // 008ef290

    int dims;                                   // +0x1c
    float axis[8];                              // +0x20
    float eps;                                  // +0x40
};

#endif
