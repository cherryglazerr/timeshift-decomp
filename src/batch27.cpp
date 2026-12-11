// Batch 27 (plain modules): the functions the 2026-12-11 tools round unlocked (rows added with
// status.py add; m3dBOX::vf10 ends with a switch jump table), then siblings chosen from their
// briefs.
#include <string.h>
#include "types/m3dBOX.h"
#include "types/gen/Gen_00d1e5d8.h"
#include "types/NodeItem.h"
#include "types/Range.h"
#include "types/Ctx_00ecc4ec.h"
#include "types/L.h"
#include "types/ResUser.h"

extern Vec3 g_baseDir;                          // 01095f64

// ---------------------------------------------------------------------------
// m3dBOX slot 10: the normal and the four corners of face `face` (0-5: -z, +x, +z, -x, -y, +y;
// anything else is face 0). Corners equal to min or max are copied whole (integer moves), the
// mixed ones member by member (x87). The switch's jump table follows the last ret.

// @match 00620c30 572 ?vf10@m3dBOX@@ m3dBOX::vf10
void m3dBOX::vf10(int face, FaceVerts *out, Vec3 *normal)
{
    if (face < 0 || face >= 6)
        face = 0;
    if (normal)
        *normal = g_boxFaceNormals[face];
    if (out == 0)
        return;
    switch (face) {
    case 0:
        out->v[0] = min;
        out->v[1].x = min.x; out->v[1].y = max.y; out->v[1].z = min.z;
        out->v[2].x = max.x; out->v[2].y = max.y; out->v[2].z = min.z;
        out->v[3].x = max.x; out->v[3].y = min.y; out->v[3].z = min.z;
        break;
    case 1:
        out->v[0].x = max.x; out->v[0].y = min.y; out->v[0].z = min.z;
        out->v[1].x = max.x; out->v[1].y = max.y; out->v[1].z = min.z;
        out->v[2] = max;
        out->v[3].x = max.x; out->v[3].y = min.y; out->v[3].z = max.z;
        break;
    case 2:
        out->v[0].x = min.x; out->v[0].y = min.y; out->v[0].z = max.z;
        out->v[1].x = max.x; out->v[1].y = min.y; out->v[1].z = max.z;
        out->v[2] = max;
        out->v[3].x = min.x; out->v[3].y = max.y; out->v[3].z = max.z;
        break;
    case 3:
        out->v[0] = min;
        out->v[1].x = min.x; out->v[1].y = min.y; out->v[1].z = max.z;
        out->v[2].x = min.x; out->v[2].y = max.y; out->v[2].z = max.z;
        out->v[3].x = min.x; out->v[3].y = max.y; out->v[3].z = min.z;
        break;
    case 4:
        out->v[0].x = max.x; out->v[0].y = min.y; out->v[0].z = min.z;
        out->v[1].x = max.x; out->v[1].y = min.y; out->v[1].z = max.z;
        out->v[2].x = min.x; out->v[2].y = min.y; out->v[2].z = max.z;
        out->v[3] = min;
        break;
    case 5:
        out->v[0].x = min.x; out->v[0].y = max.y; out->v[0].z = min.z;
        out->v[1].x = min.x; out->v[1].y = max.y; out->v[1].z = max.z;
        out->v[2] = max;
        out->v[3].x = max.x; out->v[3].y = max.y; out->v[3].z = min.z;
        break;
    }
    out->n = 4;
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 31: empty.

// @match 00922c40 1 ?vf31@Gen_00d1e5d8@@ Gen_00d1e5d8::vf31
void Gen_00d1e5d8::vf31()
{
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 36: whether the first node item's +0x08 is set (int result: setne).

// @match 00924e50 40 ?vf36@Gen_00d1e5d8@@ Gen_00d1e5d8::vf36
int Gen_00d1e5d8::vf36()
{
    NodeItem *it = nodes->items[0];
    int v = it ? it->unk_08 : 0;
    return v != 0;
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 30: unless the global context's +0x88 is set, get every node's frame into the
// second element array (when slot 7 says no, or `a` is set), then into elems. Separate loop
// variables give the second loop's `lea ecx,[eax+ebx+24h]` operand order (one shared `i` swaps it).

// @match 00922ee0 164 ?vf30@Gen_00d1e5d8@@ Gen_00d1e5d8::vf30
void Gen_00d1e5d8::vf30(int a)
{
    if (g_ctx_00ecc4ec->unk_88 != 0)
        return;
    if (!vf07() || a) {
        for (int i = 0; i < nodes->info->count; i++)
            vf11(i, &unk_18[i].frame);
    }
    for (int j = 0; j < nodes->info->count; j++)
        vf11(j, &elems[j].frame);
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 17: the box of the node called `name` (min = max = g_baseDir when none).

// @match 009265e0 174 ?vf17@Gen_00d1e5d8@@ Gen_00d1e5d8::vf17
void Gen_00d1e5d8::vf17(const char *name, m3dBOX *box)
{
    box->min = g_baseDir;
    box->max = box->min;
    for (int i = 0; i < nodes->info->count; i++) {
        if (strcmp(names[i]->name, name) == 0) {
            GetNodeBox(i, box);
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 25: set the two angles (given in degrees) of the named node's link target,
// when that target is of kind 7. The node's link is links[index - 1]; the count is read once.

// @match 00925170 200 ?vf25@Gen_00d1e5d8@@ Gen_00d1e5d8::vf25
void Gen_00d1e5d8::vf25(const char *name, const float *deg)
{
    NodeSet *ns = nodes;
    int n = ns->info->count;
    for (int i = 0; i < n; i++) {
        if (strcmp(names[i]->name, name) == 0) {
            int k = ns->index[i] - 1;
            NodeLink *l = k < 0 ? 0 : ns->links[k];
            NodeTarget *t = l->target;
            if (t && t->vf03() == 7) {
                t->angle0 = deg[0] * 0.017453292f;
                t->angle1 = deg[1] * 0.017453292f;
            }
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 26: set the two floats at +0x15c / +0x160 of the named node's item.

// @match 00925240 154 ?vf26@Gen_00d1e5d8@@ Gen_00d1e5d8::vf26
void Gen_00d1e5d8::vf26(const char *name, const float *v)
{
    NodeSet *ns = nodes;
    int n = ns->info->count;
    for (int i = 0; i < n; i++) {
        if (strcmp(names[i]->name, name) == 0) {
            int k = ns->index[i];
            NodeItem *it = k < 0 ? 0 : ns->items[k];
            it->unk_15c = v[0];
            it->unk_160 = v[1];
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// L::UnshareAll: reset the handle at +0xc0 (a temporary assigned and destroyed: EH frame), then
// give the node private copies of everything it shares, stopping at the first failure. The
// status size was 3 bytes short (status.py size 293 -> 296).

// @match 00960730 296 ?UnshareAll@L@@QAEHXZ L::UnshareAll
int L::UnshareAll()
{
    unk_c0 = RefHandle92();
    if (!UnshareName())
        return 0;
    if (p) {
        Touch();
        if (!UnshareRow3())
            return 0;
        if (!UnshareFaces())
            return 0;
        int i;
        for (i = 0; i < 5; i++) {
            if (!UnshareBuf(i))
                return 0;
            if (!UnshareRow5(i))
                return 0;
        }
        if (!UnshareRow4())
            return 0;
        for (i = 0; i < 3; i++) {
            if (!UnshareRow(i))
                return 0;
        }
        if (!Unshare985770())
            return 0;
        if (!UnshareBufSet())
            return 0;
        if (!Unshare9606d0())
            return 0;
    }
    return 1;
}

// ---------------------------------------------------------------------------
// ResUser (the L-family object with the holder at +0x28): delete every item not marked kept
// (slot 3 first; the destructor takes it out of the array, so the index steps back), then free
// the block and clear the count. The status size was 7 bytes short (106 -> 113).

// @match 00987600 113 ?ReleaseItems@ResUser@@ ResUser::ReleaseItems
void ResUser::ReleaseItems()
{
    if (res == 0)
        return;
    for (int i = 0; i < res->count; i++) {
        ResItem *it = res->handle[i];
        if (!it->IsKept()) {
            it->vf03();
            i--;
            delete it;
        }
    }
    ReleaseHandle();
    res->count = 0;
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 18: rebuild the node state (one way in modes 1/2, another otherwise). The
// IsReplay() helper gives the game's block order (an inline `mode == 1 || mode == 2` places the
// then-arm after the else-arm).

// @match 0092b920 134 ?vf18@Gen_00d1e5d8@@ Gen_00d1e5d8::vf18
void Gen_00d1e5d8::vf18(int a)
{
    if (!IsReplay() && !vf07() && !a)
        return;
    NodeState *s = stateRef->state;
    s->Apply94f040(0x1000);
    if (IsReplay())
        Rebuild92af80();
    else
        Rebuild92b5b0();
    s->Apply94d7a0(0x2001);
    if (!IsReplay()) {
        s->bits &= ~0x2000;
        s->Apply94f040(1);
        s->bits |= 0x2000;
    }
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 33 (write counterpart of slots 34/35): the flags byte (through
// Range::WriteByte, whose by-value byte lands in the dead `a` slot), then the frames, taken from
// the second element array in one case.

// @match 0092a620 255 ?vf33@Gen_00d1e5d8@@ Gen_00d1e5d8::vf33
void Gen_00d1e5d8::vf33(Range *r, int a)
{
    unk_14 = 0;
    flags = 0;
    if (!vf06())
        return;
    if (IsReplay()) {
        r->WriteByte(flags);
        return;
    }
    flags |= 7;
    int useSaved = 0;
    if (unk_10 == 0)
        unk_0c = 1;
    if (a != 0) {
        if (!vf07())
            flags &= ~2;
    } else if (!vf07()) {
        flags &= ~2;
    } else if (unk_0c == 0) {
        useSaved = 1;
        flags &= ~2;
    }
    r->WriteByte(flags);
    unk_10 = 1;
    unk_0c = vf07();
    if (flags & 4) {
        for (int i = 0; i < nodes->info->count; i++) {
            if (!useSaved)
                WriteFrame(r, &elems[i].frame);
            else
                WriteFrame(r, &unk_18[i].frame);
        }
    }
}

// ---------------------------------------------------------------------------
// L::UnshareName: while the name is shared (flags bit 7), copy it into a block of its own.

// @match 00984bb0 102 ?UnshareName@L@@ L::UnshareName
int L::UnshareName()
{
    if (!flags.IsSet(7))
        return 1;
    flags.Clear(0x80);
    char *s = name;
    if (s) {
        name = 0;
        if (!AllocName(strlen(s)))
            return 0;
        strcpy(name, s);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// L::SetPosition: vertex i of the position row, as a Vec3 or (format bit 0) quantized into the
// mesh's short bounds with w = 0x7fff.

void __fastcall QuantizeInBox(const short *center, const short *extent, const float *p, short *out);  // 0062fdb0

// @match 00949bd0 104 ?SetPosition@L@@ L::SetPosition
void L::SetPosition(int i, const Vec3 *v)
{
    BoundsOwner *t = p->q;
    if (!t->IsFormat0()) {
        Vec3 *pos = (Vec3 *)t->rows[3];
        pos[i] = *v;
    } else {
        QuantizeInBox(t->boundsMin, t->boundsMax, &v->x, (short *)t->rows[3] + i * 4);
        ((short *)t->rows[3])[i * 4 + 3] = 0x7fff;
    }
}

// ---------------------------------------------------------------------------
// 006269b0: MapRangeSafe with the source range put in order and x clamped to it (placeholder
// name; MapRangeClamped 004038b0 is the same over MapRange).

float __stdcall MapRangeSafe(float y0, float y1, float x0, float x1, float x);   // 00619070

// @match 006269b0 142 ?MapRangeSafeClamped@@ MapRangeSafeClamped
float __stdcall MapRangeSafeClamped(float y0, float y1, float x0, float x1, float x)
{
    if (x0 > x1) {
        float t = x0;
        x0 = x1;
        x1 = t;
        t = y0;
        y0 = y1;
        y1 = t;
    }
    if (x0 > x)
        return y0;
    if (x > x1)
        return y1;
    return MapRangeSafe(y0, y1, x0, x1, x);
}
