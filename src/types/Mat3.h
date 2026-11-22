#ifndef TYPES_MAT3_H
#define TYPES_MAT3_H

// A 3x3 float matrix (00635220).
struct Mat3 {
    float m[3][3];
    void Mul(const Mat3 &b, Mat3 &out) const;
};

#endif
