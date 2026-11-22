#ifndef TYPES_KEYFRAME_H
#define TYPES_KEYFRAME_H
#include "CopyBase.h"


// 0054be90 (this in ecx, o in edx)
struct Keyframe : CopyBase {
    float t0;                                   // +0x40
    float t1;                                   // +0x44
    void Assign(const Keyframe &o);
};

#endif
