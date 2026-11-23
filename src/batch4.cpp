// Batch 4 (plain, non-LTCG). Built with the project flags (/arch:SSE /fp:fast).
// Names are placeholders.
#include <string.h>
#include <xmmintrin.h>
#include "types/Vec3.h"
#include "types/Mat4.h"
#include "types/Vec3i.h"
#include "types/Tri.h"
#include "types/GlobalLock.h"
#include "types/LockedFlags.h"
#include "types/RefArray.h"
#include "types/ResARef.h"
#include "types/ResBRef.h"
#include "types/NodeList.h"
#include "types/NetAddr.h"
#include "types/Box.h"
#include "types/ScoreRow.h"
#include "types/GameWorld.h"
#include "types/RingBuffer.h"
#include "types/RenderState.h"
#include "types/CfgBlock.h"
#include "types/Frame.h"

// 00403810: float square root through the SSE scalar intrinsics. The aligned frame
// (and esp,-16) and the store/fld return come from the __m128 temporary.
// @match 00403810 32 ?SqrtF@@ SqrtF
float __stdcall SqrtF(float x)
{
    float r;
    _mm_store_ss(&r, _mm_sqrt_ss(_mm_load_ss(&x)));
    return r;
}

extern const float g_normEps;                   // 00ec6e04 = 1e-12f
extern const Vec3 g_unitY;                      // 00ec0144 = (0, 1, 0)

// 00403e00 / 00403eb0: normalise with rsqrtss and one Newton-Raphson step,
// written with scalar SSE intrinsics. A near-zero vector becomes g_unitY (00403e00)
// or is left alone and reported (00403eb0).
// Near: the original has a plain push ebp / mov ebp,esp frame; __m128 locals make cl
// add and esp,-16 (8 bytes longer). Same wall as batch3.
// @near 00403e00 167 ?Normalize@@ Normalize
void Normalize(Vec3 *v)
{
    static const float three = 3.0f, half = 0.5f;
    __m128 x = _mm_load_ss(&v->x);
    __m128 y = _mm_load_ss(&v->y);
    __m128 z = _mm_load_ss(&v->z);
    __m128 len2 = _mm_add_ss(_mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y)), _mm_mul_ss(z, z));
    if (_mm_comilt_ss(len2, _mm_load_ss(&g_normEps))) {
        *v = g_unitY;
        return;
    }
    __m128 r = _mm_rsqrt_ss(len2);
    __m128 s = _mm_mul_ss(_mm_mul_ss(_mm_load_ss(&half), r),
                          _mm_sub_ss(_mm_load_ss(&three), _mm_mul_ss(_mm_mul_ss(len2, r), r)));
    _mm_store_ss(&v->x, _mm_mul_ss(x, s));
    _mm_store_ss(&v->y, _mm_mul_ss(y, s));
    _mm_store_ss(&v->z, _mm_mul_ss(z, s));
}

// @near 00403eb0 145 ?TryNormalize@@ TryNormalize
bool TryNormalize(Vec3 *v)
{
    static const float three = 3.0f, half = 0.5f;
    __m128 x = _mm_load_ss(&v->x);
    __m128 y = _mm_load_ss(&v->y);
    __m128 z = _mm_load_ss(&v->z);
    __m128 len2 = _mm_add_ss(_mm_add_ss(_mm_mul_ss(x, x), _mm_mul_ss(y, y)), _mm_mul_ss(z, z));
    if (_mm_comilt_ss(len2, _mm_load_ss(&g_normEps)))
        return false;
    __m128 r = _mm_rsqrt_ss(len2);
    __m128 s = _mm_mul_ss(_mm_mul_ss(_mm_load_ss(&half), r),
                          _mm_sub_ss(_mm_load_ss(&three), _mm_mul_ss(_mm_mul_ss(len2, r), r)));
    _mm_store_ss(&v->x, _mm_mul_ss(x, s));
    _mm_store_ss(&v->y, _mm_mul_ss(y, s));
    _mm_store_ss(&v->z, _mm_mul_ss(z, s));
    return true;
}

// 004041f0 / 0048d2d0: rotate / transform a point by a 4x4 matrix through a temporary.
// The original keeps the 3-iteration loop rolled: a do/while keeps cl from unrolling it
// (for loops are always unrolled). Near: RotateF loads m[1][i] before m[0][i] (the
// original 004041f0 loads m[0][i] first, 4 bytes); TransformC misses by the base
// offset (add eax,10h vs 20h; 109 vs 110 bytes). RotateF's load order is the one
// 0048d2d0 has, so its `t = m0*x + m1*y` split is the lead for 0048d2d0.
// @near 004041f0 105 ?RotateF@@ RotateF
void RotateF(const Mat4 *mat, Vec3i *v)
{
    float x = v->x, y = v->y, z = v->z;
    Vec3i r;
    int i = 0;
    do {
        float t = mat->m[0][i] * x + mat->m[1][i] * y;
        r[i] = t + mat->m[2][i] * z;
        i++;
    } while (i < 3);
    *v = r;
}

// @near 0048d2d0 110 ?TransformC@@ TransformC
void TransformC(const Mat4 *mat, Vec3i *v)
{
    float x = v->x, y = v->y, z = v->z;
    Vec3i r;
    int i = 0;
    do {
        r[i] = mat->m[0][i] * x + mat->m[1][i] * y + mat->m[2][i] * z + mat->m[3][i];
        i++;
    } while (i < 3);
    *v = r;
}

// 0062aa20: unit normal of a triangle stored as three points at +4 (fastcall:
// triangle in ecx, out in edx). Same Cross as PlaneNormal (0062acd0, src/batch3_sse.cpp).
// Near: 127 vs 124 bytes; the original subtracts in the order e2.y, e1.z, e2.x, e2.z,
// e1.x, e1.y and ours starts e2.y, e2.z (also with e2 first or the cross written out).
// @near 0062aa20 124 ?TriNormal@@ TriNormal
void __fastcall TriNormal(const Tri *t, Vec3 *out)
{
    Vec3 e1 = t->p[1] - t->p[0];
    Vec3 e2 = t->p[2] - t->p[1];
    Cross(out, e1, e2);
    Normalize(out);
}

// ---------------------------------------------------------------------------
// 007a3b90: set or clear flag 0x20 under the global lock at 00ec8920.

extern GlobalLock g_lock;                       // 00ec8920

// Near (5 runs): 127 vs 125 bytes. After the init block the original re-reads mode
// (cmp byte [mode],-1); cl knows it just stored -1 and jumps straight to
// EnterCriticalSection. Not volatile (that loads into al), not an unsigned compare,
// not early returns, not an RAII guard.
// @near 007a3b90 125 ?SetFlag20@LockedFlags@@ LockedFlags::SetFlag20
void LockedFlags::SetFlag20(bool on)
{
    g_lock.Lock();
    if (on)
        flags |= 0x20;
    else
        flags &= ~0x20;
    g_lock.Unlock();
}

// ---------------------------------------------------------------------------
// 0047c430 / 00417240: an intrusive reference-counted pointer. The count lives in a
// non-primary base class, so every conversion to it carries a null check.


// @match 0047c430 104 ?ClearRefs@@ ClearRefs
void __stdcall ClearRefs(RefArray<ResARef> *a)
{
    for (int i = 0; i < a->count; i++)
        a->items[i].Reset();
    a->count = 0;
}


// @match 00417240 102 ??4?$RefPtr@UResBRef@@@@ RefPtr<ResBRef>::operator=
template struct RefPtr<ResBRef>;

// ---------------------------------------------------------------------------
// 009b86d0: insert a node before another in an intrusive list. The link is a
// non-primary base at +0x1c of the node.

// @match 009b86d0 131 ?Insert@NodeList@@ NodeList::Insert
ListIter NodeList::Insert(ListNode *node, ListIter before)
{
    if (last == 0) {
        node->next = 0;
        node->prev = 0;
        count++;
        last = node;
        first = node;
        return ListIter(node);
    }
    ListNode *b = before.p;
    node->prev = b->Prev();
    node->next = b;
    b->prev = node;
    ListNode *p = node->Prev();
    if (p == 0)
        first = node;
    else
        p->next = node;
    count++;
    return ListIter(node);
}

// ---------------------------------------------------------------------------
// 007b1300: is this 6-byte network address equal to the one at 00ebe9e4?

extern const NetAddr g_localAddr;               // 00ebe9e4

// @match 007b1300 157 ?IsLocal@NetAddr@@ NetAddr::IsLocal
int NetAddr::IsLocal() const
{
    return memcmp(this, &g_localAddr, 6) == 0;
}

// ---------------------------------------------------------------------------
// 00620850: the eight corners of a box (same class and order as Box::EmitCorners,
// 006228a0 in src/batch3_sse.cpp). Scheduling-sensitive: the original loads the box
// into registers before any store and writes the four bottom z values first; with
// Set() per corner cl reloads after every store, and without the corner references
// taken up front it loads min.z before the out pointer.

// @match 00620850 156 ?GetCorners@Box@@ Box::GetCorners
void Box::GetCorners(Vec3 *c) const
{
    Vec3 &c0 = c[0], &c1 = c[1], &c2 = c[2], &c3 = c[3];
    float x0 = min.x, y0 = min.y, z0 = min.z, x1 = max.x, y1 = max.y;
    c0.z = z0;
    c1.z = z0;
    c2.z = z0;
    c3.z = z0;
    float z1 = max.z;
    c0.x = x0; c0.y = y0;
    c1.x = x1; c1.y = y0;
    c2.x = x1; c2.y = y1;
    c3.x = x0; c3.y = y1;
    c[4].Set(x0, y0, z1);
    c[5].Set(x1, y0, z1);
    c[6].Set(x1, y1, z1);
    c[7].Set(x0, y1, z1);
}

// ---------------------------------------------------------------------------
// 00962b80: sort order for score rows: the local player's rows first (by d, then
// e), then by key, b and c (c with a 1e-4 tolerance).

extern GameWorld *g_world;                      // 00ecc4cc

inline bool IsLocalRow(const ScoreRow *r) { return r->key == g_world->localKey; }

// @match 00962b80 162 ?CompareScoreRows@@ CompareScoreRows
int __stdcall CompareScoreRows(const ScoreRow *x, const ScoreRow *y)
{
    if (IsLocalRow(x) && !IsLocalRow(y))
        return -1;
    if (!IsLocalRow(x) && IsLocalRow(y))
        return 1;
    if (IsLocalRow(x) && IsLocalRow(y)) {
        if (x->d < y->d)
            return -1;
        if (x->d > y->d)
            return 1;
        if (x->e < y->e)
            return -1;
        return x->e > y->e;
    }
    if (x->key < y->key)
        return -1;
    if (x->key > y->key)
        return 1;
    if (x->b < y->b)
        return -1;
    if (x->b > y->b)
        return 1;
    if (x->c < y->c - 1e-4f)
        return -1;
    if (x->c > y->c + 1e-4f)
        return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// 0055a090: negate the vector of every entry of a ring buffer.

// Near (4 runs): the original recomputes (start + i) % capacity (idiv) for each of
// the three reads and for the store, as if the stores to the negated temporary could
// change the buffer's fields; cl always computes it once (113-131 vs 169 bytes) with
// the temporary as a Vec3, a local with field stores, or a by-value helper.
// The -0.0f constant at 00dc8e6c is how cl negates a float under /arch:SSE.
// @near 0055a090 169 ?NegateAll@RingBuffer@@ RingBuffer::NegateAll
void RingBuffer::NegateAll()
{
    for (int i = 0; i < count; i++)
        At(i).v = -At(i).v;
}

// ---------------------------------------------------------------------------
// 0094d590: translate clear/state flags into the device mask; some bits depend on
// whether the current target has a stencil buffer.

// @match 0094d590 269 ?MaskFor@RenderState@@ RenderState::MaskFor
unsigned int RenderState::MaskFor(unsigned int f)
{
    unsigned int m = 0;
    if (f & 1) {
        m = 0x2601;
        if (HasStencil())
            m = 0x2701;
    }
    if (f & 2)
        m |= 0x3703;
    if (f & 0x800)
        m |= 0x2701;
    if (f & 0x200)
        m |= 0x200;
    if (f & 0x400)
        m |= 0x400;
    if (f & 0x100)
        m |= 0x100;
    if (f & 0x20)
        m |= 0x20;
    if (f & 0x40)
        m |= 0x40;
    if (f & 4)
        m |= 4;
    if (f & 0x10)
        m |= 0x10;
    if (f & 0x200000)
        m |= 0x200000;
    if (f & 0x1000) {
        m |= 0x3300;
        if (!HasStencil() && altMode)
            m |= 3;
    }
    if (f & 0x2000) {
        m |= 0x2200;
        if (HasStencil())
            m |= 0x100;
        else if (altMode)
            m |= 1;
    }
    return m;
}

// ---------------------------------------------------------------------------
// 009605d0: assignment of a settings block, copied member by member (with
// CfgEntry given its own operator= the entry loop counts up instead of down).


// @match 009605d0 246 ??4CfgBlock@@ CfgBlock::operator=
CfgBlock &CfgBlock::operator=(const CfgBlock &o)
{
    for (int i = 0; i < 17; i++)
        entries[i] = o.entries[i];
    for (int i = 0; i < 8; i++)
        values[i] = o.values[i];
    s0 = o.s0;
    i0 = o.i0;
    s1 = o.s1;
    c0 = o.c0;
    c1 = o.c1;
    c2 = o.c2;
    c3 = o.c3;
    c4 = o.c4;
    return *this;
}

// ---------------------------------------------------------------------------
// 0062a420: set up an orientation frame from forward and up; right is given or
// computed as forward x up. The position starts at g_frameOrigin (00ec8f20).

extern const Vec3 g_frameOrigin;                // 00ec8f20

// @match 0062a420 201 ?Set@Frame@@ Frame::Set
void Frame::Set(const Vec3 &f, const Vec3 &u, const Vec3 *r)
{
    fwd = f;
    up = u;
    if (r) {
        right = *r;
    } else {
        right.x = f.y * u.z - f.z * u.y;
        right.y = f.z * u.x - f.x * u.z;
        right.z = f.x * u.y - f.y * u.x;
    }
    pos = g_frameOrigin;
    t0 = t1 = t2 = 0.0f;
}

// ---------------------------------------------------------------------------
// 0062fdb0: quantise a point to 16-bit offsets within a box given by its center
// and half extent (both as shorts).

inline float ClampF(float v, float lo, float hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

// @match 0062fdb0 226 ?QuantizeInBox@@ QuantizeInBox
void __fastcall QuantizeInBox(const short *center, const short *extent, const float *p, short *out)
{
    out[0] = (short)(ClampF((p[0] - center[0]) / extent[0], -1.0f, 1.0f) * 32767.0f);
    out[1] = (short)(ClampF((p[1] - center[1]) / extent[1], -1.0f, 1.0f) * 32767.0f);
    out[2] = (short)(ClampF((p[2] - center[2]) / extent[2], -1.0f, 1.0f) * 32767.0f);
}
