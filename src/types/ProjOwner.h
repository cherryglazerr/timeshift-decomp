#ifndef TYPES_PROJOWNER_H
#define TYPES_PROJOWNER_H
#include "ProjCam.h"
#include "Mat4.h"

// Builds a perspective matrix for a ProjCam and scales its depth terms by zScale (00955ad0,
// next to d3dREND_DRIVER code; callers 006e8010, 006e8fa0, 006eb100, 00955fe0). Placeholder
// name.
struct ProjOwner {
    int unk_00[67];                             // +0x00 unknown
    float zScale;                               // +0x10c
    void GetProjection(const ProjCam *cam, float zn, float zf, Mat4 *out);  // 00955ad0
};

#endif
