#ifndef TYPES_VEC3_H
#define TYPES_VEC3_H

// A 3D vector of floats (12 bytes).
struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
    Vec3 operator*(float f) const { return Vec3(x * f, y * f, z * f); }
    float Dot(const Vec3 &o) const { return z * o.z + y * o.y + x * o.x; }
};

// out = a x b, all three components computed before any store.
inline void Cross(Vec3 *out, const Vec3 &a, const Vec3 &b)
{
    float cx = a.y * b.z - a.z * b.y;
    float cy = a.z * b.x - a.x * b.z;
    float cz = a.x * b.y - a.y * b.x;
    out->x = cx;
    out->y = cy;
    out->z = cz;
}

#endif
