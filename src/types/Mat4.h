#ifndef TYPES_MAT4_H
#define TYPES_MAT4_H

struct Vec3;

// A 4x4 float matrix, row-major (rows 0-2 rotation, row 3 translation).
struct Mat4 {
    float m[4][4];

    void SetTranspose(const Mat4 &src);         // 0061cce0
    // All 16 elements to 0 (inline; the perspective builders 009afdd0 / 00955ad0 overwrite
    // five of them afterwards, so cl drops those stores).
    void SetZero()
    {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                m[i][j] = 0.0f;
    }
    // Rows 3, 1, 0 and 2 to the outputs that are not 0 (00625550; placeholder name).
    void GetRows(Vec3 *pos, Vec3 *r1, Vec3 *r0, Vec3 *r2) const;
};

#endif
