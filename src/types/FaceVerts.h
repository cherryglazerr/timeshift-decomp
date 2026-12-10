#ifndef TYPES_FACEVERTS_H
#define TYPES_FACEVERTS_H
#include "Vec3.h"
#include "ApArray.h"

// PLACEHOLDER: a global Vec3 array (data 00ecc4e0, count 00ecc4e4, capacity 00ecc4e8) that
// L::GetFaceVerts (00961320) reads face corners from after growing it to at least 1 element.
extern ApArray<Vec3> g_faceVertTable;

// PLACEHOLDER: a polygon of n corners, at most 4: L::GetFaceVerts fills 3, the box face query
// m3dBOX::vf10 (00620c30, slot 10 of the m3dVOL shapes) fills 4.
struct FaceVerts {
    int n;                                      // +0x00
    Vec3 v[4];                                  // +0x04
};

#endif
