// Batch 22: functions of 100-300 bytes in plain modules, each started from tools\brief.py.
#include <string.h>
#include "types/GRASS_LOD_ENUM_CALLBACK.h"
#include "types/DECAL_LOD_ENUM_CALLBACK.h"
#include "types/vidPASS.h"
#include "types/Rec64Table.h"
#include "ap_alloc.h"
#include "types/KindVec.h"
#include "types/Range.h"
#include "types/NamedRec68.h"
#include "types/SlotPool.h"
#include "types/BitMasks3.h"
#include "types/L.h"
#include "types/Mat4.h"
#include "types/LChildIter.h"
#include "types/BlendPose.h"
#include "types/PairEntry.h"
#include "types/SlotTable32.h"
#include "types/HandleSet.h"

// ---------------------------------------------------------------------------
// 009444c0: mark this mesh and its children (recursively) that pred accepts.

// Near (scratch builds only, no counted run): every instruction matches but the frame: the
// game reserves 16 bytes (sub esp, 0x10) where ours reserves 4 (push ecx), so the stack slots
// of head and the arguments are 12 bytes apart; probably a larger iterator object.
// (near, parked) 009444c0 114 ?MarkIf@L@@ L::MarkIf
void L::MarkIf(unsigned int mask, int (__fastcall *pred)(L *l, int a))
{
    if (!this)
        return;
    LChildIter it(children);
    if (mask & 0x10000)
        mask |= 0x1000;
    if (!pred || pred(this, 0))
        marks |= mask;
    for (; it.More(); it.Next())
        it.cur->MarkIf(mask, pred);
}

// ---------------------------------------------------------------------------
// 00794180: give every handle of both lists back to the owner's releaser. Placeholder name.

// @match 00794180 107 ?ReleaseHandles@@ ReleaseHandles
void __stdcall ReleaseHandles(HandleSet *s)
{
    HandleReleaser *rel = s->owner->releaser;
    for (int k = 0; k < 2; k++) {
        for (int i = 0; i < s->lists[k].count; i++) {
            if (s->lists[k].data[i].handle) {
                rel->Release(k, s->lists[k].data[i].handle);
                s->lists[k].data[i].handle = 0;
            }
        }
    }
    s->unk_5c = 0;
}

// ---------------------------------------------------------------------------
// 00949470: empty slots, no current entry.

// @match 00949470 128 ??0SlotTable32@@ SlotTable32::SlotTable32
SlotTable32::SlotTable32()
{
    for (int i = 0; i < 32; i++)
        slots[i] = 0;
    unk_3a0 = -1;
    unk_3a4 = 0;
    unk_3a8 = 0;
    unk_3ac = 0;
}

// ---------------------------------------------------------------------------
// 009b83c0: mark every entry keyed (a, c) removed in both arrays.

// @match 009b83c0 108 ?RemoveKey@PairLists@@ PairLists::RemoveKey
void PairLists::RemoveKey(int a, int c)
{
    for (int i = firstStart; i < first.count; i++) {
        if (first.data[i].a == a && first.data[i].c == c)
            first.data[i].a = 0;
    }
    for (int j = 0; j < second.count; j++) {
        if (second.data[j].a == a && second.data[j].c == c)
            second.data[j].a = 0;
    }
}

// ---------------------------------------------------------------------------
// 0096e100: scale the valid offset and rotation of a pose.

// @match 0096e100 119 ?Scale@BlendPose@@ BlendPose::Scale
void BlendPose::Scale(float w)
{
    if (flags.Has(2))
        unk_04 *= w;
    if (flags.Has(4))
        rot *= w;
}

// ---------------------------------------------------------------------------
// 00944400: set the mode byte of this mesh and of every child, recursively.

// Near (scratch builds only, no counted run): same blocks; the game zeroes all three iterator
// fields first and fills head/cur when `this` is not 0, keeping the mode in eax; ours keeps
// `this` in edi and the mode in ecx.
// (near, parked) 00944400 102 ?SetMode@L@@ L::SetMode
void L::SetMode(unsigned char mode)
{
    LChildIter it(LChildIter::FirstOf(this));
    unsigned char cur = p ? p->unk_b5 : 2;
    if (mode != cur && p) {
        p->unk_b5 = mode;
        flags2.Clear(0x40000);
    }
    for (; it.More(); it.Next())
        it.cur->SetMode(mode);
}
#include "types/FloatMat4.h"
#include "types/FivePlus48.h"
#include "types/DirHolder.h"

static const float g_dirEps = 1e-6f;           // 00d2024c (named const of its module)

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// ---------------------------------------------------------------------------
// 009a5750: set the vector; a non-flat one (y not about 0) clears flag bits 13-14.

// @match 009a5750 102 ?SetDir@DirHolder@@ DirHolder::SetDir
void DirHolder::SetDir(const Vec3 &v)
{
    dir = v;
    Vec3 d = v;
    if (FAbs(d.y) < g_dirEps)
        return;
    if (flags.IsBit13())
        flags.Clear(0x6000);
}

// ---------------------------------------------------------------------------
// 00919310 / 00928cf0: explicit member-wise assignments.

// @match 00919310 103 ??4FloatMat4@@ FloatMat4::operator=
FloatMat4 &FloatMat4::operator=(const FloatMat4 &o)
{
    m[0][0] = o.m[0][0];
    m[0][1] = o.m[0][1];
    m[0][2] = o.m[0][2];
    m[0][3] = o.m[0][3];
    m[1][0] = o.m[1][0];
    m[1][1] = o.m[1][1];
    m[1][2] = o.m[1][2];
    m[1][3] = o.m[1][3];
    m[2][0] = o.m[2][0];
    m[2][1] = o.m[2][1];
    m[2][2] = o.m[2][2];
    m[2][3] = o.m[2][3];
    m[3][0] = o.m[3][0];
    m[3][1] = o.m[3][1];
    m[3][2] = o.m[3][2];
    m[3][3] = o.m[3][3];
    return *this;
}

// Near (scratch builds only, no counted run): the five floats match through x87, but the
// 48-byte rest is 12 plain dword moves in the game; as one struct cl uses rep movsd, as four
// Vec3 it rebases the source pointer.
// (near, parked) 00928cf0 109 ??4FivePlus48@@ FivePlus48::operator=
FivePlus48 &FivePlus48::operator=(const FivePlus48 &o)
{
    f[0] = o.f[0];
    f[1] = o.f[1];
    f[2] = o.f[2];
    f[3] = o.f[3];
    f[4] = o.f[4];
    v0 = o.v0;
    v1 = o.v1;
    v2 = o.v2;
    v3 = o.v3;
    return *this;
}

// ---------------------------------------------------------------------------
// 00949ad0: the mesh's bounds, stored as shorts in Q.

// @match 00949ad0 114 ?GetBounds@L@@ L::GetBounds
void L::GetBounds(Vec3 *mn, Vec3 *mx)
{
    Q *t = p->q;
    mn->x = (float)t->boundsMin[0];
    mn->y = (float)t->boundsMin[1];
    mn->z = (float)t->boundsMin[2];
    mx->x = (float)t->boundsMax[0];
    mx->y = (float)t->boundsMax[1];
    mx->z = (float)t->boundsMax[2];
}

// ---------------------------------------------------------------------------
// 00625550: matrix rows to the outputs given.

// @match 00625550 102 ?GetRows@Mat4@@ Mat4::GetRows
void Mat4::GetRows(Vec3 *pos, Vec3 *r1, Vec3 *r0, Vec3 *r2) const
{
    if (pos) {
        pos->x = m[3][0];
        pos->y = m[3][1];
        pos->z = m[3][2];
    }
    if (r1) {
        r1->x = m[1][0];
        r1->y = m[1][1];
        r1->z = m[1][2];
    }
    if (r0) {
        r0->x = m[0][0];
        r0->y = m[0][1];
        r0->z = m[0][2];
    }
    if (r2) {
        r2->x = m[2][0];
        r2->y = m[2][1];
        r2->z = m[2][2];
    }
}

// ---------------------------------------------------------------------------
// 00951140: binary search by name over inline entries.

// @match 00951140 109 ?Find@NamedRec68Array@@ NamedRec68Array::Find
int NamedRec68Array::Find(const char *name, NamedRec68Compare cmp)
{
    int lo = 0;
    int hi = count;
    while (lo != hi) {
        int mid = (lo + hi) >> 1;
        int c = cmp(data[mid], name);
        if (c > 0)
            hi = mid;
        else if (c < 0)
            lo = mid + 1;
        else
            return mid;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 0095c6d0: the next used entry after `after` (from the first when it is 0), or 0.

// Near (scratch builds only, no counted run): the game starts the scan with the null `after`
// itself in eax (i = 0); cl materialises the 0 (xor) in every spelling tried (if, ternary,
// early return).
// (near, parked) 0095c6d0 101 ?NextUsed@SlotPool@@ SlotPool::NextUsed
SlotPoolEntry *SlotPool::NextUsed(SlotPoolEntry *after)
{
    int i = 0;
    if (after)
        i = after - entries + 1;
    for (; i < 1000; i++) {
        if (entries[i].used)
            return &entries[i];
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 009b2880: sizes and interleaved axis masks.

// @match 009b2880 101 ?Init@BitMasks3@@ BitMasks3::Init
void BitMasks3::Init(unsigned int x, unsigned int y, unsigned int z)
{
    ny = y;
    nx = x;
    nz = z;
    mx = 0;
    my = 0;
    mz = 0;
    unk_18 = 0;
    unk_1c = 0;
    unk_20 = 0;
    unsigned int size = 1;
    unsigned int bit = 1;
    unsigned int more;
    do {
        more = 0;
        if (size < x) {
            mx |= bit;
            bit += bit;
            more = bit;
        }
        if (size < y) {
            my |= bit;
            bit += bit;
            more = bit;
        }
        if (size < z) {
            mz |= bit;
            bit += bit;
            more = bit;
        }
        size += size;
    } while (more);
}

// ---------------------------------------------------------------------------
// 00982180: write the kind, then the vector for kinds 1-3.

// @match 00982180 133 ?Save@KindVec@@ KindVec::Save
void KindVec::Save(Range *r)
{
    r->WriteByte(kind);
    if (kind == 1 || kind == 2 || kind == 3) {
        r->WriteFloat(v.x);
        r->WriteFloat(v.y);
        r->WriteFloat(v.z);
    }
}

// ---------------------------------------------------------------------------
// 00973f70: rebuild the array with n entries; entry i moves to map[i] (dropped when out of
// range).

// Near (scratch builds only, no counted run): all but the tail match; the game copies n to
// eax and stores +0x0c from eax after the push of the old block (ours stores ebp before it);
// unk_0c = n / = items.count / chained with count all give ours.
// (near, parked) 00973f70 132 ?Remap@Rec64Table@@ Rec64Table::Remap
void Rec64Table::Remap(const short *map, int n)
{
    Rec64Array fresh;
    fresh.SetCapacity(n);
    for (short i = 0; i < items.count; i++) {
        int j = map[i];
        if (j < n)
            fresh.data[j] = items.data[i];
    }
    Rec64 *old = items.data;
    items.data = fresh.data;
    items.count = n;
    items.capacity = fresh.capacity;
    unk_0c = n;
    apFree(old);
}

// ---------------------------------------------------------------------------
// GRASS_LOD_ENUM_CALLBACK::Visit: the grass LOD defines' permutations of every visited mask.

// @match 007c9e60 115 ?Visit@GRASS_LOD_ENUM_CALLBACK@@ GRASS_LOD_ENUM_CALLBACK::Visit
int GRASS_LOD_ENUM_CALLBACK::Visit(vidDEFINE_MASK mask, int a, int b)
{
    int ids[6] = { 111, 0, 1, 2, 3, 8 };
    return vidPASS::CountPermutations(inner, mask, a, b, ids, 6);
}

// @match 007cc880 116 ?Visit@DECAL_LOD_ENUM_CALLBACK@@ DECAL_LOD_ENUM_CALLBACK::Visit
int DECAL_LOD_ENUM_CALLBACK::Visit(vidDEFINE_MASK mask, int a, int b)
{
    int ids[5] = { 3, 4, 5, 0, 2 };
    int n = 5;
    if (a & 8)
        n = 3;
    return vidPASS::CountPermutations(inner, mask, a, b, ids, n);
}
