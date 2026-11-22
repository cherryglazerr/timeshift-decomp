// Batch 4, whole-program functions (/GL, /LTCG), 150-200 bytes. Names are placeholders.

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
};

float __stdcall SqrtF(float x);                 // 00403810 (nogl_stubs.cpp)

// ---------------------------------------------------------------------------
// 0061fb80: squared distance from a point to the box (box in eax, point in ecx,
// result returned in xmm0). Same Box as 00620850 (src/batch4.cpp).

struct Box {
    int unk00, unk04;
    Vec3 min;                                   // +0x08
    Vec3 max;                                   // +0x14
    float DistSq(const Vec3 &p) const;
};

// @match 0061fb80 164 ?DistSq@Box@@ Box::DistSq
float Box::DistSq(const Vec3 &p) const
{
    float dx = 0.0f, dy = 0.0f, dz = 0.0f;
    if (p.x < min.x)
        dx = min.x - p.x;
    else if (p.x > max.x)
        dx = p.x - max.x;
    if (p.y < min.y)
        dy = min.y - p.y;
    else if (p.y > max.y)
        dy = p.y - max.y;
    if (p.z < min.z)
        dz = min.z - p.z;
    else if (p.z > max.z)
        dz = p.z - max.z;
    return dx * dx + dy * dy + dz * dz;
}

// ---------------------------------------------------------------------------
// 00631dd0: index of the point nearest to p, -1 when there are none (p in eax,
// points in ecx, count on the stack).

// Near (3 runs): same length; in our link LTCG passes n in ebx (no stack slot to
// reuse for bestDist, sub esp,14h), the original takes n on the stack. Busy registers
// at the harness call site did not change that; the game's caller is not known.
// @near 00631dd0 199 ?FindNearest@@ FindNearest
int FindNearest(const Vec3 &p, const Vec3 *pts, int n)
{
    int best = -1;
    float bestDist = 2000000.0f;
    float px = p.x, py = p.y, pz = p.z;
    for (int i = 0; i < n; i++) {
        Vec3 d(px - pts[i].x, py - pts[i].y, pz - pts[i].z);
        float dist = SqrtF(d.x * d.x + d.y * d.y + d.z * d.z);
        if (dist < bestDist) {
            best = i;
            bestDist = dist;
        }
    }
    return best;
}

// ---------------------------------------------------------------------------
// 0062bc00: is the polygon convex (no right turn beyond a 1e-5 tolerance)?
// Polygon in edi. The original takes the corner references in the order b, a, c.

struct Vec2 { float x, y; };

struct Poly2 {
    int count;
    Vec2 pts[16];                               // +0x04
    const Vec2 &Pt(int i) const { return pts[i % count]; }
};

inline int SignEps(float v)
{
    if (v > 1e-5f)
        return 1;
    if (v < -1e-5f)
        return -1;
    return 0;
}

inline float Turn(const Vec2 &a, const Vec2 &b, const Vec2 &c)
{
    return (b.y - c.y) * a.x - (b.x - c.x) * a.y + b.x * c.y - c.x * b.y;
}

// @match 0062bc00 172 ?IsConvex@@ IsConvex
int IsConvex(const Poly2 *poly)
{
    for (int i = 0; i < poly->count; i++) {
        const Vec2 &b = poly->Pt(i + 1);
        const Vec2 &a = poly->Pt(i);
        const Vec2 &c = poly->Pt(i + 2);
        if (SignEps(Turn(a, b, c)) < 0)
            return 0;
    }
    return 1;
}

// ---- definitions the link needs (not part of the comparison) ----
struct Batch4cRoots {
    Box box;
    Vec3 p;
    Vec3 pts[8];
    int n;
    Poly2 poly;
    float d;
    int r;
    void Go();
};

void Batch4cRoots::Go()
{
    d = box.DistSq(p);
    // the game calls FindNearest with every register busy (count on the stack)
    int a0 = r, a1 = n, a2 = (int)d, a3 = poly.count;
    for (int i = 0; i < n; i++) {
        a0 += FindNearest(pts[i], pts, i) * a1;
        a1 ^= a2 + i;
        a2 += a3 * i;
        a3 -= a0;
    }
    r = a0 + a1 + a2 + a3;
    r += IsConvex(&poly);
}

typedef void (Batch4cRoots::*FnBatch4c)();
volatile FnBatch4c g_rootBatch4c = &Batch4cRoots::Go;
Batch4cRoots *volatile g_rootBatch4cObj;

void LTCG_ROOTS_batch4c()
{
    (g_rootBatch4cObj->*g_rootBatch4c)();
}
