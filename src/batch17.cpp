// Batch 17: medium functions (150-600 bytes) in plain modules, each started from
// tools\brief.py.
#include <stdlib.h>
#include "types/Range.h"
#include "types/SaveRec.h"
#include "types/Mat4.h"
#include "types/gen/Gen_00d1e5d8.h"
#include "types/gen/Gen_00d1fb0c.h"
#include "types/L.h"
#include "types/LChildIter.h"
#include "ap_alloc.h"
#include "types/sslCT_FUNC_BASE.h"
#include "types/Ray.h"
#include "types/GroupTable.h"
#include "types/LookupTable.h"
#include "types/FrameOwner.h"
#include "types/gen/Gen_00d1ebd4.h"
#include "types/gen/Gen_00d1fb5c.h"

extern const Vec3 g_frameOrigin;                // 00ec8f20
extern const float g_half;                      // 00d1d618 = 0.5f (named const of its module)
static const float g_hundred = 100.0f;          // 00d1d610 (named const of its module)
static const float g_one = 1.0f;                // 00d1d5d4 (as in LookupSlot.h)
#include <string.h>

extern Vec3 g_baseDir;                          // 01095f64

// ---------------------------------------------------------------------------
// 00934f30: write an int in 1-5 bytes. The first byte holds a length prefix (0, 10, 110,
// 1110, 11110), the sign bit and the high bits; the rest follow high to low. 0xf8 alone
// stands for 0x80000000.

// (near, parked: the game saves this in edi at entry and computes the sign with
// `xor ecx,ecx / setl cl`; ours keeps this in ecx for the whole function, so every scratch
// register shifts and ours is 18 bytes shorter. Int/bool sign, abs()/ternary/if forms and
// the store order did not change it.)
// 00934f30 341 ?WritePackedInt@Range@@ Range::WritePackedInt
void Range::WritePackedInt(int v)
{
    unsigned char buf[5];
    if (v == (int)0x80000000) {
        buf[0] = 0xf8;
        Write(buf, 1, 1);
        return;
    }
    int neg = v < 0;
    int a = abs(v);
    int n;
    if (a < 0x40) {
        buf[0] = (unsigned char)((neg ? 0x40 : 0) | a);
        n = 1;
    } else if (a < 0x2000) {
        buf[1] = (unsigned char)a;
        buf[0] = (unsigned char)((neg ? 0x20 : 0) | (a >> 8) | 0x80);
        n = 2;
    } else if (a < 0x100000) {
        buf[2] = (unsigned char)a;
        buf[1] = (unsigned char)(a >> 8);
        buf[0] = (unsigned char)((neg ? 0x10 : 0) | (a >> 16) | 0xc0);
        n = 3;
    } else if (a < 0x8000000) {
        buf[3] = (unsigned char)a;
        buf[2] = (unsigned char)(a >> 8);
        buf[1] = (unsigned char)(a >> 16);
        buf[0] = (unsigned char)((neg ? 8 : 0) | (a >> 24) | 0xe0);
        n = 4;
    } else {
        buf[4] = (unsigned char)a;
        buf[3] = (unsigned char)(a >> 8);
        buf[2] = (unsigned char)(a >> 16);
        buf[1] = (unsigned char)(a >> 24);
        buf[0] = (unsigned char)((neg ? 4 : 0) | 0xf0);
        n = 5;
    }
    Write(buf, n, 1);
}

// ---------------------------------------------------------------------------
// 00933960: read an int written by WritePackedInt.

// @match 00933960 349 ?ReadPackedInt@Range@@ Range::ReadPackedInt
void Range::ReadPackedInt(int *out)
{
    unsigned char b[5];
    int v;
    int neg;
    Read(&b[0], 1, 1);
    if (!(b[0] & 0x80)) {
        v = b[0] & 0x3f;
        neg = (b[0] >> 6) & 1;
    } else if (!(b[0] & 0x40)) {
        Read(&b[1], 1, 1);
        v = ((b[0] & 0x1f) << 8) | b[1];
        neg = (b[0] >> 5) & 1;
    } else if (!(b[0] & 0x20)) {
        Read(&b[1], 2, 1);
        v = ((((b[0] & 0xf) << 8) | b[1]) << 8) | b[2];
        neg = (b[0] >> 4) & 1;
    } else if (!(b[0] & 0x10)) {
        Read(&b[1], 3, 1);
        v = ((((((b[0] & 7) << 8) | b[1]) << 8) | b[2]) << 8) | b[3];
        neg = (b[0] >> 3) & 1;
    } else if (!(b[0] & 8)) {
        Read(&b[1], 4, 1);
        v = ((((((b[1] << 8) | b[2]) << 8) | b[3]) << 8) | b[4]);
        neg = (b[0] >> 2) & 1;
    } else {
        *out = (int)0x80000000;
        return;
    }
    if (neg)
        v = -v;
    *out = v;
}

// ---------------------------------------------------------------------------
// 00953930: write the record to a stream.

// @match 00953930 173 ?Save@SaveRec@@ SaveRec::Save
void SaveRec::Save(Range *r)
{
    r->WriteByte(unk_06);
    r->WriteShort(unk_08);
    r->WriteByte(unk_04);
    r->WriteInt(unk_0c);
    r->Write(&unk_10, sizeof(unk_10), 4);
    r->WriteShort(unk_1c);
    r->WriteFloat(unk_00);
}

// ---------------------------------------------------------------------------
// 0092a050: write a frame's translation and rows 1 and 2 to a stream (this is not used;
// called directly from 0092a6xx with an element's matrix).

// @match 0092a050 165 ?WriteFrame@Gen_00d1e5d8@@ Gen_00d1e5d8::WriteFrame
void Gen_00d1e5d8::WriteFrame(Range *r, const Mat4 *m)
{
    Vec3 v[3];
    v[0].Set(m->m[3][0], m->m[3][1], m->m[3][2]);
    v[1].Set(m->m[1][0], m->m[1][1], m->m[1][2]);
    v[2].Set(m->m[2][0], m->m[2][1], m->m[2][2]);
    r->Write(&v[0], sizeof(Vec3), 4);
    r->Write(&v[1], sizeof(Vec3), 4);
    r->Write(&v[2], sizeof(Vec3), 4);
}

// ---------------------------------------------------------------------------
// 00989ca0 (Gen_00d1fb0c slot 8): write the float at +0x28 as chunk 0x168, then an empty
// chunk 1.

// @match 00989ca0 178 ?vf08@Gen_00d1fb0c@@ Gen_00d1fb0c::vf08
void Gen_00d1fb0c::vf08(Range *r)
{
    RangeChunk c;
    r->BeginChunk(0x168, &c);
    r->WriteFloat(unk_28);
    r->EndChunk(&c);
    RangeChunk d;
    r->BeginChunk(1, &d);
    r->EndChunk(&d);
}

// ---------------------------------------------------------------------------
// 009730f0: free the buffer set the table holds at +0x44 (unless bit 6 says it is not
// owned) and reset the two slots that describe it.

// @match 009730f0 150 ?ReleaseBufSet@L@@ L::ReleaseBufSet
void L::ReleaseBufSet()
{
    QBufSet *s = p->q->bufSet;
    if (s) {
        if (!IsBit6()) {
            apFree(s->buf3c);
            apFree(s->buf2c);
            apFree(s->buf1c);
            apFree(s->buf10);
            apFree(s->buf04);
            delete s;
        }
        Touch();
        p->q->bufSet = 0;
        unk_00 &= ~0x3c;
        p->slots[15].Reset();
        p->slots[16].Reset();
    }
}

// ---------------------------------------------------------------------------
// 00985310: free block i (0-4) of the table unless the object's flag 0x8000 << i says it is
// not owned, then do the same for every child that has data and the flag set.

// @match 00985310 181 ?ReleaseBuf@L@@ L::ReleaseBuf
void L::ReleaseBuf(unsigned int i)
{
    if (!p)
        return;
    if (i > 4)
        return;
    if (!(flags.bits & (0x8000 << i)))
        apFree(p->q->bufs[i]);
    Touch();
    p->q->bufs[i] = 0;
    flags.Clear(0x8000 << i);
    for (LChildIter it(children); it.More(); it.Next()) {
        L *c = it.cur;
        if (c->IsBit28() && (c->flags.bits & (0x8000 << i)))
            c->ReleaseBuf(i);
    }
    p->slots[5 + i].Reset();
}

// ---------------------------------------------------------------------------
// 009858f0: the same for row 4 of the table (flag bit 4, slot 1).

// @match 009858f0 152 ?ReleaseRow4@L@@ L::ReleaseRow4
void L::ReleaseRow4()
{
    if (!p)
        return;
    if (!IsBit4())
        apFree(p->q->rows[4]);
    Touch();
    p->q->rows[4] = 0;
    flags.Clear(0x10);
    for (LChildIter it(children); it.More(); it.Next()) {
        L *c = it.cur;
        if (c->IsBit28() && c->IsBit4())
            c->ReleaseRow4();
    }
    p->slots[1].Reset();
}

// ---------------------------------------------------------------------------
// 00910870: sslCT_FUNC_BASE constructor.

// (near, parked: `name = ""` needs apSTRING(const char *) inlined, which cl .762 never does
// (the batch16 wall); ours calls it and also gets an EH frame, while the game has no unwind
// code at all: either name's type has no destructor or Register/apFree are nothrow there.)
// 00910870 179 ??0sslCT_FUNC_BASE@@ sslCT_FUNC_BASE::sslCT_FUNC_BASE
sslCT_FUNC_BASE::sslCT_FUNC_BASE()
    : unk_10(0), unk_14(0), unk_18(0), unk_1c(0), unk_20(0), unk_24(0), unk_28(0), unk_2c(0), unk_30(0), unk_34(0), unk_38(0), unk_3c(0), unk_40(0), unk_44(0), unk_48(0), unk_4c(0), unk_50(0), unk_54(0), unk_58(0), unk_5c(0), unk_60(0)
{
    unk_04 = 0;
    unk_08 = 0;
    name = "";
}

// ---------------------------------------------------------------------------
// 0091c150: Ray constructor: transform a local origin and direction by m.

// @match 0091c150 224 ??0Ray@@ Ray::Ray
Ray::Ray(const Mat4 *m, const Vec3 *localDir, const Vec3 *localOrigin)
    : origin(g_baseDir), dir(g_baseDir)
{
    origin.x = m->m[0][0] * localOrigin->x + m->m[1][0] * localOrigin->y + m->m[2][0] * localOrigin->z + m->m[3][0];
    origin.y = m->m[0][1] * localOrigin->x + m->m[1][1] * localOrigin->y + m->m[2][1] * localOrigin->z + m->m[3][1];
    origin.z = m->m[0][2] * localOrigin->x + m->m[1][2] * localOrigin->y + m->m[2][2] * localOrigin->z + m->m[3][2];
    RotateDir(m, localDir, &dir);
}

// ---------------------------------------------------------------------------
// 00947d70: remove the first node with this id from every group; a group left empty is
// removed from the table.

// (near, parked: control flow and size identical; the game keeps this in esi and the group in
// edi, ours the other way round, and the game addresses groups[i] afresh for the emptiness test
// and the memmove where ours reuses one sum. A for loop with break/goto, a while loop with
// continue and an inline Group::Find all gave the same registers.)
// 00947d70 173 ?Remove@GroupTable@@ GroupTable::Remove
void GroupTable::Remove(int id)
{
    int n = count;
    int i = 0;
    while (i < n) {
        Group &g = groups[i];
        GroupNode *node = g.Find(id);
        if (node) {
            g.Unlink(node);
            delete node;
            g.count--;
            if (groups[i].head == 0) {
                memmove(&groups[i], &groups[i + 1], (count - i - 1) * sizeof(Group));
                count--;
                n--;
                continue;
            }
        }
        i++;
    }
}

// ---------------------------------------------------------------------------
// 009515c0: index of the entry with this name, -1 if none (or no name).

// (near, parked: the game keeps result in its stack slot (push ecx) through the loop, stores i
// there when found and reloads it to return; cl propagates the -1 and returns -1 / i directly,
// with no slot, 7 bytes longer. One attempt.)
// 009515c0 156 ?FindIndex@LookupTable@@ LookupTable::FindIndex
int LookupTable::FindIndex(const char *name)
{
    int result = -1;
    if (name) {
        int n = Count();
        for (int i = 0; i < n; i++) {
            LookupInfo *info = Find(i);
            if (info && strcmp(name, info->name) == 0) {
                result = i;
                break;
            }
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// 00939fc0: FrameState constructor. The members construct themselves, then the body clears
// them again and sets the positions to g_frameOrigin.

// (near, parked: identical except where `push 0x6c` (the memset size) falls: the game pushes it
// before the first colour's zero stores, ours after them (a scheduling tie-break). ColorF with an
// init list and memset(this, 0, 0x6c) changed nothing. 3 attempts.)
// 00939fc0 339 ??0FrameState@@ FrameState::FrameState
FrameState::FrameState()
{
    memset(&unk_00, 0, sizeof(Block9) * 3);
    unk_6c = 0;
    unk_70 = g_frameOrigin;
    unk_7c = g_frameOrigin;
    unk_a8 = g_frameOrigin;
    unk_88.Clear();
    unk_98.Clear();
    unk_b4.Clear();
}

// ---------------------------------------------------------------------------
// 0093ab00: reset the frame state and give it its default colours and sizes.

// (near, parked: same size; the game loads g_half and builds the grey temporary before the
// 200-byte state assignment, ours after it, and the game reads 100.0f once. g_half is an extern
// const (batch15's recorded name), which cl must assume can alias the state; a static const
// would rename it. Named colour locals changed nothing. 3 attempts, stuck on scheduling.)
// 0093ab00 264 ?InitState@FrameOwner@@ FrameOwner::InitState
void FrameOwner::InitState()
{
    flags |= 0x6008;
    state = FrameState();
    state.unk_b4 = ColorF(g_half, g_half, g_half, g_one);
    state.unk_88 = ColorF(g_one, g_one, g_one, g_one);
    state.unk_6c = 1;
    state.unk_70.x = state.unk_70.y = state.unk_70.z = g_hundred;
    unk_68 = g_baseDir;
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 28. Inactive (flag bit 0 clear): switch to mode 1 unless already in mode 1 or
// 2. Active: back to mode 0 from 1 or 2, hand every node its element's frame, then the vectors
// (the elements' own with flag bit 1 and a nonzero argument, else g_baseDir twice), then slots 8
// and 18.

extern int g_flag_00e273cc;                     // 00e273cc (meaning unknown)

// @match 00922f90 410 ?vf28@Gen_00d1e5d8@@ Gen_00d1e5d8::vf28
void Gen_00d1e5d8::vf28(int a)
{
    if (unk_14 == 0)
        return;
    if (!(flags & 1)) {
        if (mode == 1 || mode == 2)
            return;
        vf02(1);
        return;
    }
    if (mode == 1 || mode == 2)
        vf02(0);
    int i;
    for (i = 0; i < nodes->info->count; i++)
        vf10(i, &elems[i].frame);
    if (a == 0) {
        for (i = 0; i < nodes->info->count; i++)
            vf13(i, &g_baseDir, &g_baseDir);
        if (g_flag_00e273cc)
            vf08(1);
        else
            vf08(0);
    } else {
        if (flags & 2) {
            for (i = 0; i < nodes->info->count; i++)
                vf13(i, &elems[i].unk_0c, &elems[i].unk_18);
        } else {
            for (i = 0; i < nodes->info->count; i++)
                vf13(i, &g_baseDir, &g_baseDir);
        }
        vf08(flags & 2);
    }
    vf18(a);
}

// ---------------------------------------------------------------------------
// Gen_00d1ebd4 slot 6: the keys hold durations; turn them into running times and scale those
// to 0..1 (key 0 at 0, the last at 1). Splines with implicit times are left alone.

// (near, parked: everything but n's register is identical, including the out-of-line Time(n)
// (00615350) where cl's inliner gives up as the game's did. The game computes n in ecx, compares
// loop 1 against its stack slot and keeps it in ecx through loop 2 and the last store; ours uses
// eax and the slot the other way round (2 bytes shorter). Separate loop variables changed nothing.
// 2 attempts.)
// 00623ad0 394 ?vf06@Gen_00d1ebd4@@ Gen_00d1ebd4::vf06
void Gen_00d1ebd4::vf06()
{
    int n = count - 1;
    SetTime(0, 0.0f);
    for (int i = 0; i < n; i++)
        SetTime(i + 1, Time(i) + Time(i + 1));
    for (int j = 0; j < n; j++)
        SetTime(j, Time(j) / Time(n));
    SetTime(n, 1.0f);
}

// ---------------------------------------------------------------------------
// Gen_00d1fb5c slot 7: light every vertex of the mesh from g_lightPos (clamped N.L, times the
// mesh's level, 0..255) and write it as the alpha of a white colour into row `row` of its table.

extern Vec3 g_lightPos;                         // 00ecf5fc (placeholder name)
void __cdecl Normalize(Vec3 *v);                // 00403e00

// (near, parked: identical up to the mesh pointer: the game reads mesh into eax for the level
// and copies it to ebx for Touch, ours loads it into ebx once (3 bytes shorter, then other
// registers in the colour store). The dot product matched once written as Vec3::Dot; separate
// clamp result and an inline SetCell-style helper (scratch) did not move the register. 4 attempts.)
// 00989e90 331 ?vf07@Gen_00d1fb5c@@ Gen_00d1fb5c::vf07
int Gen_00d1fb5c::vf07()
{
    for (int i = 0; i < mesh->unk_14; i++) {
        Vec3 p;
        Vec3 n;
        mesh->GetPoint(i, &p, 1);
        mesh->GetNormal(i, &n);
        Vec3 d = g_lightPos - p;
        Normalize(&d);
        float dot = n.Dot(d);
        if (dot < 0.0f)
            dot = 0.0f;
        else if (dot > g_one)
            dot = g_one;
        float v = mesh->p->level * dot;
        float a;
        if (v < 0.0f)
            a = 0.0f;
        else if (v > 255.0f)
            a = 255.0f;
        else
            a = v;
        int r = row;
        L *m = mesh;
        m->Touch();
        m->p->q->rows[r][i] = ((unsigned char)(int)a << 24) | 0xffffff;
    }
    return 1;
}
