// Batch 18: medium functions (150-600 bytes) in plain modules, each started from
// tools\brief.py.
#include <string.h>
#include "types/L.h"
#include "types/LChildIter.h"
#include "ap_alloc.h"
#include "types/m3dBOX.h"
#include "types/m3dOBB.h"

#include "types/FlagList.h"
#include "types/MatBlockOwner.h"
#include "types/SaveRecList.h"
#include "types/PackSet.h"
#include "types/gen/Gen_00988310.h"
#include "types/gen/Gen_00dacd70.h"
#include "types/WrapRange.h"
#include "types/BlendPose.h"

extern Vec3 g_baseDir;                          // 01095f64
static const float g_one = 1.0f;               // 00d1d5d4 (named const, as in LookupSlot.h)
static const float g_scaleEps = 1e-6f;         // 00d1f45c (named const of its module, like
                                                // g_mapEps 00d1f478)

float __stdcall MapRangeClamped(float y0, float y1, float x0, float x1, float x);   // 004038b0
float __stdcall WrapFloat(float x, float lo, float hi);    // 0045bd30 (placeholder name)
extern const float g_half;                      // 00d1d618 = 0.5f (named const of its module)

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// Equal within the range tolerance (00950da0).
inline bool Near(float x, float y)
{
    return FAbs(x - y) < 0.0005f;
}

// The middle one of a, b and x: x clamped to the range between a and b.
inline float Mid3(float a, float b, float x)
{
    float mn = x;
    float mx = a;
    if (x > a) {
        mn = a;
        mx = x;
    }
    if (mn > b)
        return mn;
    if (b > mx)
        return mx;
    return b;
}

extern Range *g_saveRange;                      // 00ed2758
extern const Vec3 g_unitX;                      // 00ec0138
extern const Vec3 g_unitY;                      // 00ec0144
extern const Vec3 g_unitZ;                      // 00ec0150

// ---------------------------------------------------------------------------
// 00623000: the box as an oriented box: corner at min, the unit axes, edge lengths max - min.

// @match 00623000 151 ?ToOBB@m3dBOX@@ m3dBOX::ToOBB
void m3dBOX::ToOBB(m3dOBB *out) const
{
    out->origin = min;
    out->axis[0] = g_unitX;
    out->axis[1] = g_unitY;
    out->axis[2] = g_unitZ;
    out->size.x = max.x - min.x;
    out->size.y = max.y - min.y;
    out->size.z = max.z - min.z;
}

// ---------------------------------------------------------------------------
// 00985570: free row i (0-2) of the table unless the object's flag 0x1000 << i says it is not
// owned, then do the same for every child that has data and the flag set.

// @match 00985570 181 ?ReleaseRow@L@@ L::ReleaseRow
void L::ReleaseRow(unsigned int i)
{
    if (!p)
        return;
    if (i > 2)
        return;
    if (!(flags.bits & (0x1000 << i)))
        apFree(p->q->rows[i]);
    Touch();
    p->q->rows[i] = 0;
    flags.Clear(0x1000 << i);
    for (LChildIter it(children); it.More(); it.Next()) {
        L *c = it.cur;
        if (c->IsBit28() && (c->flags.bits & (0x1000 << i)))
            c->ReleaseRow(i);
    }
    p->slots[2 + i].Reset();
}

// ---------------------------------------------------------------------------
// 00985b80: the same for rows 5 + i (flag 0x100000 << i, slot 10 + i), with no range check.

// @match 00985b80 174 ?ReleaseRow5@L@@ L::ReleaseRow5
void L::ReleaseRow5(unsigned int i)
{
    if (!p)
        return;
    if (!(flags.bits & (0x100000 << i)))
        apFree(p->q->rows[5 + i]);
    Touch();
    p->q->rows[5 + i] = 0;
    flags.Clear(0x100000 << i);
    for (LChildIter it(children); it.More(); it.Next()) {
        L *c = it.cur;
        if (c->IsBit28() && (c->flags.bits & (0x100000 << i)))
            c->ReleaseRow5(i);
    }
    p->slots[10 + i].Reset();
}

// ---------------------------------------------------------------------------
// 00985a50: use row 4 of another object from element n on (not owned: flag bit 4), with a
// stride of 4 or 12 bytes by the format; slot 1 remembers the source and the byte offset.

// @match 00985a50 166 ?ShareRow4@L@@ L::ShareRow4
int L::ShareRow4(L *src, int n)
{
    if (!p || !src->p || IsBit4() || !src->p->q->rows[4])
        return 0;
    Touch();
    int stride = 12;
    if (TestFormat(2))
        stride = 4;
    ReleaseRow4();
    int *base = src->p->q->rows[4];
    Touch();
    p->q->rows[4] = (int *)((char *)base + stride * n);
    flags.Set(0x10);
    p->slots[1].Set((int)src, stride * n);
    return 1;
}

// ---------------------------------------------------------------------------
// 009854b0: resize row i (0-2) to n entries; new entries are filled with 0xff bytes.

// @match 009854b0 181 ?ResizeRow@L@@ L::ResizeRow
int L::ResizeRow(unsigned int i, int n)
{
    if (p) {
        if (i <= 2) {
            int *old = p->q->rows[i];
            int fresh = old == 0;
            int *row = (int *)apRealloc(old, n * 4, 0, 0);
            if (!row && n > 0)
                return 0;
            if (fresh)
                memset(row, -1, n * 4);
            else if (n > unk_14)
                memset(row + unk_14, -1, (n - unk_14) * 4);
            Touch();
            p->q->rows[i] = row;
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0097aa30: bit 0 of every item as one byte in chunk 0, then an empty chunk 1.

// @match 0097aa30 193 ?Save@FlagList@@ FlagList::Save
void FlagList::Save(Range *r)
{
    RangeChunk c;
    r->BeginChunk(0, &c);
    for (int i = 0; i < count; i++)
        r->WriteByte(items[i]->flags & 1);
    r->EndChunk(&c);
    RangeChunk d;
    r->BeginChunk(1, &d);
    r->EndChunk(&d);
}

// ---------------------------------------------------------------------------
// 009bbe40: the matrix block's count and matrices as chunk 0x306 of the global save stream,
// then an empty chunk 1.

// @match 009bbe40 214 ?Save@MatBlockOwner@@ MatBlockOwner::Save
void MatBlockOwner::Save()
{
    MatBlock *b = block;
    RangeChunk c;
    g_saveRange->BeginChunk(0x306, &c);
    g_saveRange->WriteInt(b->count);
    g_saveRange->Write(b->mats, b->count * sizeof(Mat4), 4);
    g_saveRange->EndChunk(&c);
    g_saveRange->WriteEnd();
}

// ---------------------------------------------------------------------------
// Gen_00988310 slot 8 (inherited by Gen_00d9276c, Gen_00d9b94c, Gen_00d9b9c8): the float at
// +0x28 as chunk 0x104, then an empty chunk 1 (as Gen_00d1fb0c::vf08 00989ca0 with 0x168).
// Plain module: the matched neighbours 00989c20/00989ca0 are plain, although the classes'
// deleting destructors (other modules) are LTCG.

// @match 00988a40 178 ?vf08@Gen_00988310@@ Gen_00988310::vf08
void Gen_00988310::vf08(Range *r)
{
    RangeChunk c;
    r->BeginChunk(0x104, &c);
    r->WriteFloat(unk_28);
    r->EndChunk(&c);
    RangeChunk d;
    r->BeginChunk(1, &d);
    r->EndChunk(&d);
}

// ---------------------------------------------------------------------------
// Gen_00dacd70 slot 8: the base record, then the int at +0x40 as chunk 0x140 and an empty
// chunk 1.

// @match 00989510 179 ?vf08@Gen_00dacd70@@ Gen_00dacd70::vf08
void Gen_00dacd70::vf08(Range *r)
{
    RangeChunk c;
    Gen_00988310::vf08(r);
    r->BeginChunk(0x140, &c);
    r->WriteInt(unk_40);
    r->EndChunk(&c);
    RangeChunk d;
    r->BeginChunk(1, &d);
    r->EndChunk(&d);
}

// ---------------------------------------------------------------------------
// 00953a60: five fields, the record count and every record.

// @match 00953a60 179 ?Save@SaveRecList@@ SaveRecList::Save
void SaveRecList::Save(Range *r)
{
    r->WriteInt(unk_00);
    r->WriteInt(unk_14);
    r->WriteInt(unk_18);
    r->WriteInt(unk_04);
    r->Write(&unk_08, sizeof(Vec3), 4);
    r->WriteInt(count);
    for (int i = 0; i < count; i++)
        recs[i].Save(r);
}

// ---------------------------------------------------------------------------
// 009341e0: read the next chunk header; at the end marker (tag 1) return 1, else step back
// over the header and return 0.

// @match 009341e0 156 ?PeekEnd@Range@@ Range::PeekEnd
int Range::PeekEnd()
{
    RangeChunk c;
    c.tag = 0xffff;
    c.start = start;
    Read(&c.tag, 2, 2);
    if (!IsBit4())
        Read(&c.size, 4, 4);
    if (c.tag != 1) {
        Skip(-2);
        if (!IsBit4())
            Skip(-4);
        return 0;
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 00914170: a PackSet: the sum and count of the items' values, each value, the head's four
// floats, then the byte array with its count.

// (near, parked: identical except that the set lives in esi and the stream in edi where the
// game has them the other way round; an inline PackSet::Total for the sum loop did not change
// it. Register-role wall.)
// 00914170 315 ?SavePackSet@@ SavePackSet
void __stdcall SavePackSet(Range *r, PackSet *s)
{
    r->WriteInt(s->Total());
    r->WriteInt(s->count);
    for (int i = 0; i < s->count; i++)
        r->WriteInt(s->items[i].unk_10);
    PackHead *h = s->head;
    r->WriteFloat(h->unk_10);
    r->WriteFloat(h->unk_14);
    r->WriteFloat(h->unk_18);
    r->WriteFloat(h->unk_1c);
    r->WriteInt(s->byteCount);
    for (int i = 0; i < s->byteCount; i++)
        r->WriteByte(s->bytes[i]);
}

// ---------------------------------------------------------------------------
// 00970d00: set l's center to the mean of the centers of the nodes its buffer set lists that
// have bit 19 set (g_baseDir is the start of the sum); unchanged when there is none.

// (near, parked: same unrolled loop (cl's 4x unroll as in the game), but the game keeps l and the
// buffer set in memory, loads each node's three floats before adding them into the sum
// registers and scales the sum in place, storing as it goes; ours keeps l in a register,
// commutes the adds and the scaling and stores at the end (539 vs 489 bytes). A copied center,
// direct adds and in-place scaling did not converge. 3 attempts.)
// 00970d00 489 ?UpdateCenter@@ UpdateCenter
void __stdcall UpdateCenter(L *l)
{
    QBufSet *s = l->p->q->bufSet;
    Vec3 sum = g_baseDir;
    int n = 0;
    for (int i = 0; i < s->count10; i++) {
        L *e = l->scene->nodes[s->buf10[i]];
        if (e->unk_00 & 0x80000) {
            sum.x += e->center.x;
            sum.y += e->center.y;
            sum.z += e->center.z;
            n++;
        }
    }
    if (n > 0) {
        float inv = g_one / (float)n;
        sum.x *= inv;
        sum.y *= inv;
        sum.z *= inv;
        l->center = sum;
    }
}

// ---------------------------------------------------------------------------
// 0096dfd0: the inverse pose: offset negated, rotation copied and passed to 006275f0, scale
// inverted; a part this pose lacks is cleared in out, and so is the scale when out's scale is
// already g_baseDir.

// @match 0096dfd0 301 ?Invert@BlendPose@@ BlendPose::Invert
void BlendPose::Invert(BlendPose *out) const
{
    out->flags.Set(0xe);
    if (flags.bits & 2) {
        out->unk_04.x = -unk_04.x;
        out->unk_04.y = -unk_04.y;
        out->unk_04.z = -unk_04.z;
    } else {
        out->flags.Clear(2);
    }
    if (flags.bits & 4) {
        out->rot = rot;
        out->rot.Normalize();
    } else {
        out->flags.Clear(4);
    }
    if ((flags.bits & 8) && !(FAbs(out->scale.x - g_baseDir.x) < g_scaleEps &&
                          FAbs(out->scale.y - g_baseDir.y) < g_scaleEps &&
                          FAbs(out->scale.z - g_baseDir.z) < g_scaleEps)) {
        out->scale.x = g_one / scale.x;
        out->scale.y = g_one / scale.y;
        out->scale.z = g_one / scale.z;
    } else {
        out->flags.Clear(8);
    }
    out->unk_00 = g_one;
}

// ---------------------------------------------------------------------------
// 00950da0: is v inside the range from a to b (in the range's direction, wrapping past the
// period), with a tolerance of 0.0005? An empty range contains nothing.

// (near, parked: every instruction is the game's, but cl places the shared `return 0` after the
// first increasing-range test and the `return 1` blocks at the end, while the game has one
// `return 0` at the very end and shares the first `return 1` block (cross-jumping). Nested ifs
// with a single `return 0` moved the `return 0` to the end but duplicated the `return 1` blocks;
// a ternary for the range end was further off. 3 attempts.)
// 00950da0 301 ?Contains@WrapRange@@ WrapRange::Contains
int WrapRange::Contains(float v, float a, float b)
{
    if (mode == 0) {
        if (Near(a, b))
            return 0;
        if (b > a) {
            if (Near(period, b)) {
                if (v + 0.0005f > a && b + 0.0005f >= v)
                    return 1;
            } else {
                if (v + 0.0005f > a && b - 0.0005f >= v)
                    return 1;
            }
            return 0;
        }
        if (b + 0.0005f >= v || v > a - 0.0005f)
            return 1;
        return 0;
    }
    if (Near(a, b))
        return 0;
    if (a > b) {
        if (a > v - 0.0005f && v + 0.0005f >= b)
            return 1;
        return 0;
    }
    if (b + 0.0005f >= v || v > a - 0.0005f)
        return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// 00951260: the value at time t: t mapped from [0, length] onto the span from the start end
// (lo going up, the period going down), then wrapped or clamped into the range.

// (near, parked: identical but for the inline Mid3 clamp, where the game keeps the base in xmm0
// and the value in xmm1 (so the larger one ends in xmm0 and shares the 0.0 return's store);
// ours has them the other way round. The single result variable fixed the returns; the Mid3
// parameter order did not change the registers. xmm naming wall, 3 attempts.)
// 00951260 344 ?Eval@WrapRange@@ WrapRange::Eval
float WrapRange::Eval(float t)
{
    if (0.0001f > length)
        length = 0.0001f;
    float r;
    if (mode == 0) {
        float base = lo;
        t = MapRangeClamped(0.0f, span, 0.0f, length, t) + base;
        if (wrap > g_half)
            r = WrapFloat(wrap + t, base, period);
        else
            r = Mid3(base, period, t);
    } else if (mode == 1) {
        float base = period;
        t = MapRangeClamped(span, 0.0f, 0.0f, length, t) + base;
        if (wrap > g_half)
            r = WrapFloat(wrap + t, base, lo);
        else
            r = Mid3(base, lo, t);
    } else {
        r = 0.0f;
    }
    return r;
}
