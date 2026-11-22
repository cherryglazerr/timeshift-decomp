// These match exactly only with /arch:SSE /fp:fast in the project flags (with x87 code
// they fail).
// Names are placeholders.
#include "types/Vec3.h"
#include "types/Mat4.h"
#include "types/PointSink.h"
#include "types/Box.h"

// ---------------------------------------------------------------------------
// 00403830 / 004038b0: linear remap of x from [x0,x1] to [y0,y1].

// @match 00403830 117 ?MapRange@@ MapRange
float __stdcall MapRange(float y0, float y1, float x0, float x1, float x)
{
    if (x1 < x0) {
        float t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    float d = x1 - x0;
    if (d < 1e-6f)
        return y0;
    return ((y1 - y0) * (x - x0)) / d + y0;
}

// @match 004038b0 142 ?MapRangeClamped@@ MapRangeClamped
float __stdcall MapRangeClamped(float y0, float y1, float x0, float x1, float x)
{
    if (x0 > x1) {
        float t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    if (x < x0)
        return y0;
    if (x > x1)
        return y1;
    return MapRange(y0, y1, x0, x1, x);
}

// ---------------------------------------------------------------------------
// 0062acd0: unit normal of the triangle a, b, c.

void Normalize(Vec3 *v);                        // 00403e00

// @match 0062acd0 140 ?PlaneNormal@@ PlaneNormal
void __fastcall PlaneNormal(const Vec3 *a, const Vec3 *b, const Vec3 *c, Vec3 *out)
{
    Vec3 e1 = *b - *a;
    Vec3 e2 = *c - *b;
    Cross(out, e1, e2);
    Normalize(out);
}

// ---------------------------------------------------------------------------
// 006228a0: transform the eight corners of a box and hand them to a point sink.

void TransformPoints(const Mat4 *m, int n, const Vec3 *src, int srcStride, Vec3 *dst, int dstStride);   // 0061d4b0

// @match 006228a0 231 ?EmitCorners@Box@@ Box::EmitCorners
void Box::EmitCorners(const Mat4 *m, PointSink *sink) const
{
    Vec3 c[8];
    c[0].Set(min.x, min.y, min.z);
    c[1].Set(max.x, min.y, min.z);
    c[2].Set(max.x, max.y, min.z);
    c[3].Set(min.x, max.y, min.z);
    c[4].Set(min.x, min.y, max.z);
    c[5].Set(max.x, min.y, max.z);
    c[6].Set(max.x, max.y, max.z);
    c[7].Set(min.x, max.y, max.z);
    TransformPoints(m, 8, c, sizeof(Vec3), c, sizeof(Vec3));
    sink->AddPoints(c, 8);
}
