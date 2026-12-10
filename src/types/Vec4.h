#ifndef TYPES_VEC4_H
#define TYPES_VEC4_H

// Four floats (16 bytes), e.g. the (0, 0, 0, 1) default of LookupSlot.
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    void operator*=(float f)                    // BlendPose::Scale 0096e100
    {
        x *= f;
        y *= f;
        z *= f;
        w *= f;
    }
    void Normalize();                           // 006275f0 (placeholder name; called on a
                                                // pose rotation by 0096dfd0)
};

#endif
