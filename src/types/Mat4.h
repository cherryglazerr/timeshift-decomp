#ifndef TYPES_MAT4_H
#define TYPES_MAT4_H

// A 4x4 float matrix, row-major (rows 0-2 rotation, row 3 translation).
struct Mat4 {
    float m[4][4];

    void SetTranspose(const Mat4 &src);         // 0061cce0
};

#endif
