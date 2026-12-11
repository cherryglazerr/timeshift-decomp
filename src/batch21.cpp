// Batch 21: functions of 100-300 bytes in plain modules, each started from tools\brief.py.
#include <string.h>
#include "types/L.h"
#include "types/gen/Gen_00d1e5d8.h"
#include "types/InputDevice.h"
#include "types/DIPROPDWORD.h"
#include "types/DIDATAFORMAT.h"
#include "types/vidDRIVER.h"
#include "types/vidRENDERER.h"
#include "types/IdSet.h"
#include "types/m3dBOX.h"
#include "types/PackedRec.h"
#include "types/RangeMapper.h"
#include "types/NamedRecArray.h"
#include "types/Mat3Set.h"
#include "types/KeyTimeOwner.h"
#include "types/SaveObj.h"
#include "types/Range.h"

float __stdcall MapRangeClamped(float y0, float y1, float x0, float x1, float x);   // 004038b0

// ---------------------------------------------------------------------------
// 00984a30: ResHolder (L's mesh, was P) constructor. Near (scratch builds only, no counted run):
// every instruction matches but the game stores +0xac before the two -1 stores; cl puts it after
// them (body or initializer list alike).

// (near, parked) 00984a30 139 ??0ResHolder@@ ResHolder::ResHolder
ResHolder::ResHolder() : unk_ac(0)
{
    unk_90 = -1;
    unk_b0 = -1;
    unk_88[0] = 0;
    unk_b2 = 0xff;
    unk_88[1] = 0;
    count = 0;
    handle = 0;
    unk_94 = 0;
    unk_b4 = 0;
    unk_b5 = 0;
    q = 0;
    unk_b3 = 0;
    unk_9c = 0.0f;
    unk_a0 = 0.0f;
    unk_b6 = 0x80;
}

// ---------------------------------------------------------------------------
// 00924da0: the item of the node with the given name (0 if none).

// @match 00924da0 144 ?FindItem@Gen_00d1e5d8@@ Gen_00d1e5d8::FindItem
NodeItem *Gen_00d1e5d8::FindItem(const apSTRING &name)
{
    NodeSet *ns = nodes;
    int n = ns->info->count;
    for (int i = 0; i < n; i++) {
        if (strcmp(name.CStr(), names[i]->name) == 0) {
            int k = ns->index[i];
            return k < 0 ? 0 : ns->items[k];
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 009a5150: read the three float blocks.

// @match 009a5150 107 ?Load@Mat3Set@@ Mat3Set::Load
void Mat3Set::Load(Range *r)
{
    int i;
    for (i = 0; i < 9; i++)
        r->Read(&unk_00[i], 4, 4);
    for (i = 0; i < 9; i++)
        r->Read(&unk_24[i], 4, 4);
    for (i = 0; i < 9; i++)
        r->Read(&unk_48[i], 4, 4);
}

// ---------------------------------------------------------------------------
// 00963ec0: the entry for (id, time), or 0. Near (scratch builds only, no counted run): the
// game passes the key pointer's slot for both Find arguments (no comparator temporary) and
// frees a constant 0 (it knows the key's block is untouched although &kp escapes); ours stores
// a comparator byte and reloads the block. No unwind code in the game, so the key type has no
// destructor (the free is explicit).

// (near, parked) 00963ec0 120 ?Lookup@KeyTimeOwner@@ KeyTimeOwner::Lookup
KeyTime *KeyTimeOwner::Lookup(unsigned int id, float time)
{
    KeyTime key;
    key.id = id;
    key.time = time;
    KeyTime *kp = &key;
    int i = keys.Find(kp, KeyTimeCompare());
    KeyTime *found = i >= 0 ? keys.data[i] : 0;
    key.buf.Free();
    return found;
}

// ---------------------------------------------------------------------------
// 0098a9d0: write a SaveObj's state.

extern Quant g_saveQuant;                       // 00ecf610 (quantisation range of the float)

// @match 0098a9d0 149 ?Save@SaveObj@@ SaveObj::Save
void SaveObj::Save(Range *r)
{
    r->WriteByte(flags & 1);
    r->Write(&body->unk_44, sizeof(Vec3), 4);
    r->WriteFloat(body->unk_68);
    float f = 0.0f;
    if (linkA)
        f = linkA->unk_04;
    else if (linkB)
        f = linkB->unk_04;
    r->WriteQuant(f, &g_saveQuant);
}

// ---------------------------------------------------------------------------
// 009623e0: move cur towards target by rate * dt, without passing it. Placeholder name.

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// @match 009623e0 104 ?Approach@@ Approach
float __stdcall Approach(float cur, float target, float rate, float dt)
{
    float step = rate * dt;
    float r;
    if (FAbs(cur - target) < step)
        r = target;
    else if (target > cur)
        r = step + cur;
    else
        r = cur - step;
    return r;
}

// ---------------------------------------------------------------------------
// 00963000: binary search by name (as KeyTimeArray::Find 009630c0 by id and time).

// @match 00963000 126 ?Find@NamedRecArray@@ NamedRecArray::Find
int NamedRecArray::Find(const char *const &name, NamedRecCompare cmp)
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
// 009539e0: read a PackedRec from a stream.

// @match 009539e0 125 ?Load@PackedRec@@ PackedRec::Load
void PackedRec::Load(Range *r)
{
    r->Read(&unk_06, 1, 1);
    r->Read(&unk_08, 2, 2);
    unsigned char b;
    r->Read(&b, 1, 1);
    unk_04 = b;
    PackedRecPos &pos = unk_0c;
    r->Read(&pos.unk_00, 4, 4);
    r->Read(&pos.unk_04, sizeof(Vec3), 4);
    r->Read(&unk_1c, 2, 2);
    r->Read(&unk_00, 4, 4);
}

// ---------------------------------------------------------------------------
// 009513c0: map x by the mode.

// @match 009513c0 110 ?Map@RangeMapper@@ RangeMapper::Map
float RangeMapper::Map(float x)
{
    float r;
    if (mode == 2)
        r = 0.0f;
    else if (mode == 0)
        r = MapRangeClamped(0.0f, unk_54, unk_44, unk_48, x);
    else
        r = MapRangeClamped(unk_54, 0.0f, unk_48, unk_44, x);
    return r;
}

// ---------------------------------------------------------------------------
// 006212a0: scale a box about its centre. Not attempted (scratch builds only): the game
// computes (max - min) * 0.5 for all three axes first and the centre's * 0.5 last; under
// /fp:fast every spelling tried (scalars, Vec3 operators, centre/half helpers, 7 variants)
// reassociates or schedules differently.

// (parked) 006212a0 188 ?Scale@m3dBOX@@ m3dBOX::Scale
void m3dBOX::Scale(float sx, float sy, float sz)
{
    float hx = (max.x - min.x) * 0.5f * sx;
    float hy = (max.y - min.y) * 0.5f * sy;
    float hz = (max.z - min.z) * 0.5f * sz;
    float cx = (min.x + max.x) * 0.5f;
    float cy = (min.y + max.y) * 0.5f;
    float cz = (min.z + max.z) * 0.5f;
    min.x = cx - hx;
    min.y = cy - hy;
    min.z = cz - hz;
    max.x = hx + cx;
    max.y = hy + cy;
    max.z = hz + cz;
}

// ---------------------------------------------------------------------------
// IdSet::Clear (next to batch11's IdSet::Remove). Not attempted (scratch builds only): cl keeps
// the constant 1 in a register for the +1 updates, the IdSet::Remove wall of batch11.

// (parked) 00949250 107 ?Clear@IdSet@@ IdSet::Clear
void IdSet::Clear()
{
    for (int b = 0; b < numBuckets; b++) {
        IdNode **slot = &buckets[b];
        if (*slot) {
            IdNode *n = *slot;
            while (n) {
                IdNode *next = n->next;
                freeNodes.Append(n);
                n = next;
            }
        }
    }
    numBuckets = 0;
    count = 0;
}

// ---------------------------------------------------------------------------
// vidDRIVER slot 11: reset the renderer's states (as slot 22 does at frame end), then 007ad4e0.

extern vidRENDERER *g_vidRenderer;              // 010363ec
void vid_007ad4e0();                            // 007ad4e0 (name unknown; walks g_frameSink's list)

// @match 0076ff50 101 ?vf11@vidDRIVER@@ vidDRIVER::vf11
void vidDRIVER::vf11()
{
    g_vidRenderer->vf48(0, 0);
    g_vidRenderer->vf47(0);
    for (int i = 0; i < 16; i++)
        g_vidRenderer->vf62(i, 0);
    g_vidRenderer->vf63(0, 0);
    vid_007ad4e0();
}

// ---------------------------------------------------------------------------
// _inpINPUT (InputDevice) slot 22: create the keyboard device (as slot 27 the mouse).

extern "C" const GUID GUID_SysKeyboard;         // 00d6a480
extern "C" const DIDATAFORMAT c_dfDIKeyboard;   // 00d6b6ec
void ResetKeys();                               // 007bc250 (placeholder name; clears global key state)
#define DIPROP_BUFFERSIZE ((const GUID *)1)

// @match 007bbed0 131 ?vf22@InputDevice@@ _inpINPUT::vf22
int InputDevice::vf22()
{
    DIPROPDWORD prop;
    prop.diph.dwSize = sizeof(DIPROPDWORD);
    prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    prop.diph.dwObj = 0;
    prop.diph.dwHow = 0;
    prop.dwData = 30;
    if (dinput->CreateDevice(GUID_SysKeyboard, &keyboard, 0) != 0)
        goto fail;
    if (keyboard->SetDataFormat(&c_dfDIKeyboard) != 0)
        goto fail;
    if (keyboard->SetProperty(DIPROP_BUFFERSIZE, &prop.diph) != 0)
        goto fail;
    ResetKeys();
    return 1;
fail:
    return 0;
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slot 1: ApplyNode on every node with the given name.

// @match 00925390 145 ?vf01@Gen_00d1e5d8@@ Gen_00d1e5d8::vf01
void Gen_00d1e5d8::vf01(const char *name, int a)
{
    for (int i = 0; i < nodes->info->count; i++) {
        int k = nodes->index[i];
        NodeItem *it = k < 0 ? 0 : nodes->items[k];
        if (strcmp(names[i]->name, name) == 0)
            ApplyNode(it, i, a);
    }
}

// ---------------------------------------------------------------------------
// L::ShareRow: use row i (0-2) of another object from entry n on, next to batch19's ShareRow5

// @match 009856e0 144 ?ShareRow@L@@ L::ShareRow
int L::ShareRow(unsigned int i, L *src, int n)
{
    unsigned int mask;
    if (!p || !src->p || (flags.bits & (mask = 0x1000 << i)) || !src->p->q->rows[i])
        return 0;
    Touch();
    ReleaseRow(i);
    SetRow(i, src->p->q->rows[i] + n);
    flags.Set(mask);
    p->slots[2 + i].Set((int)src, n * 4);
    return 1;
}
