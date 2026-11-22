#ifndef TYPES_VEC3I_H
#define TYPES_VEC3I_H

// A Vec3 with indexed component access (004041f0 / 0048d2d0).
struct Vec3i {
    float x, y, z;
    float &operator[](int i) { return (&x)[i]; }
};

#endif
