#ifndef TYPES_FLOATMAT4_H
#define TYPES_FLOATMAT4_H

// Sixteen floats with an explicit member-wise assignment (00919310 copies them one by one
// through x87, not as dwords). Placeholder name (a 4x4 matrix would fit; called from 009199b0).
struct FloatMat4 {
    float m[4][4];                              // +0x00
    FloatMat4 &operator=(const FloatMat4 &o);   // 00919310
};

#endif
