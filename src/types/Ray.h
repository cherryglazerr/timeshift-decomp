#ifndef TYPES_RAY_H
#define TYPES_RAY_H
#include "Vec3.h"
#include "Mat4.h"

// A point and a direction, built in world space from a matrix (0091c150). Placeholder name.
struct Ray {
    Vec3 origin;                                // +0x00
    Vec3 dir;                                   // +0x0c
    Ray(const Mat4 *m, const Vec3 *localDir, const Vec3 *localOrigin);   // 0091c150
};

// 00404180: out = v rotated by the upper 3x3 of m (row vector convention). Placeholder name.
void RotateDir(const Mat4 *m, const Vec3 *v, Vec3 *out);

#endif
