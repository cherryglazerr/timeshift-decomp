// Batch 4, whole-program functions (/GL, /LTCG), 200-300 bytes. Names are placeholders.

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
};
struct Mat4 { float m[4][4]; };

float __stdcall SqrtF(float x);                 // 00403810 (nogl_stubs.cpp)
float __stdcall MapRangeClamped(float y0, float y1, float x0, float x1, float x); // 004038b0

// ---------------------------------------------------------------------------
// 0042f250: input response curve (value by reference in eax): a smoothstep on
// [-1, 1], and beyond that a slow linear ramp out to 1.5 at 20. The negative
// branch passes x0 = 1, x1 = 20 as the game does.

inline float SmoothStep01(float t)
{
    if (t < 0.0f)
        return 0.0f;
    if (t > 1.0f)
        return 1.0f;
    return (3.0f - 2.0f * t) * t * t;
}

// @match 0042f250 209 ?ResponseCurve@@ ResponseCurve
float ResponseCurve(const float &x)
{
    if (x >= -1.0f && x <= 1.0f)
        return SmoothStep01((x - -1.0f) * 0.5f) * 2.0f - 1.0f;
    if (x > 1.0f)
        return MapRangeClamped(1.0f, 1.5f, 1.0f, 20.0f, x);
    return MapRangeClamped(-1.0f, -1.5f, 1.0f, 20.0f, x);
}

// ---------------------------------------------------------------------------
// 0061d6b0: transform a list of points (matrix in eax, source in esi, destination
// on the stack). Each component is written straight into the destination. A member
// function: the callee pops dst (ret 4). status.csv said 206 bytes; the function
// ends with a second ret 4 at 0061d77e, so it is 209.

struct PointList {
    int count;
    Vec3 pts[16];                               // +0x04
};

struct XForm {
    float m[4][4];
    void Apply(const PointList *src, PointList *dst) const;
};

// @match 0061d6b0 209 ?Apply@XForm@@ XForm::Apply
void XForm::Apply(const PointList *src, PointList *dst) const
{
    for (int i = 0; i < src->count; i++) {
        Vec3 &d = dst->pts[i];
        const Vec3 &s = src->pts[i];
        d.x = s.x * m[0][0] + s.y * m[1][0] + s.z * m[2][0] + m[3][0];
        d.y = s.x * m[0][1] + s.y * m[1][1] + s.z * m[2][1] + m[3][1];
        d.z = s.x * m[0][2] + s.y * m[1][2] + s.z * m[2][2] + m[3][2];
    }
    dst->count = src->count;
}

// ---------------------------------------------------------------------------
// 00472f60: is p within 0.5 of either end point (this in esi, p in eax)? A
// zero-size object never is.

struct Segment {
    char pad[0x54];
    float width;                                // +0x54
    float height;                               // +0x58
    Vec3 end;                                   // +0x5c
    Vec3 start;                                 // +0x68
    int Touches(const Vec3 &p) const;
};

// @match 00472f60 228 ?Touches@Segment@@ Segment::Touches
int Segment::Touches(const Vec3 &p) const
{
    if (height < 1e-6f || width < 1e-6f)
        return 0;
    float px = p.x, py = p.y, pz = p.z;
    Vec3 d(px - start.x, py - start.y, pz - start.z);
    if (SqrtF(d.x * d.x + d.y * d.y + d.z * d.z) < 0.5f)
        return 1;
    Vec3 e(px - end.x, py - end.y, pz - end.z);
    if (SqrtF(e.x * e.x + e.y * e.y + e.z * e.z) < 0.5f)
        return 1;
    return 0;
}

// ---- definitions the link needs (not part of the comparison) ----
struct Batch4eRoots {
    float v;
    float r;
    Mat4 m;
    XForm xf;
    PointList a, b;
    Segment seg;
    Vec3 p;
    int hit;
    void Go();
};

void Batch4eRoots::Go()
{
    r = ResponseCurve(v);
    xf.Apply(&a, &b);
    hit = seg.Touches(p);
}

typedef void (Batch4eRoots::*FnBatch4e)();
volatile FnBatch4e g_rootBatch4e = &Batch4eRoots::Go;
Batch4eRoots *volatile g_rootBatch4eObj;

void LTCG_ROOTS_batch4e()
{
    (g_rootBatch4eObj->*g_rootBatch4e)();
}
