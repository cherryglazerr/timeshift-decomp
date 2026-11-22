// Batch 5, part B (plain, non-LTCG): Saber functions of 300-600 bytes.
// Names are placeholders unless noted.
#include "types/MeshBuffer.h"
#include "types/InputDevice.h"
#include "types/BindingIter.h"
#include "types/ShaderRenderer.h"
#include "types/LockGuard.h"
#include "types/PooledObj.h"
#include "types/RefPtr.h"
#include "types/AdjGraph.h"

// ---------------------------------------------------------------------------
// 00971280: bytes of vertex data for the buffer's vertex count, from the format's
// streams and their packed flags.

// Near (6 attempts): 307 vs 309 bytes. Body and layout as in the game; the game keeps
// m in eax and geometry in edx, so its early return needs xor eax,eax. Here geometry is
// loaded into eax and the null return reuses it. Tried: geometry as a local, the
// count read first (puts m in eax but geometry still in eax), one shared return
// (hoists size = 0), return inside the if.
// @near 00971280 309 ?GetVertexDataSize@@ GetVertexDataSize
int __stdcall GetVertexDataSize(const MeshBuffer *m)
{
    const GeometryDesc *g = m->geometry;
    if (!g)
        return 0;
    int n = m->vertexCount;
    const VertexFormat *f = g->format;
    int size = n * 12;                          // positions
    if (f->IsPackedNormal())
        size += n * 4;
    else
        size += n * 12;
    if (f->uv[0]) {
        if (f->packedUv0)
            size += n * 4;
        else
            size += n * 8;
    }
    if (f->vec4[0]) {
        if (f->packedVec40)
            size += n * 4;
        else
            size += n * 16;
    }
    if (f->uv[1]) {
        if (f->packedUv1)
            size += n * 4;
        else
            size += n * 8;
    }
    if (f->vec4[1]) {
        if (f->packedVec41)
            size += n * 4;
        else
            size += n * 16;
    }
    if (f->uv[2]) {
        if (f->packedUv2)
            size += n * 4;
        else
            size += n * 8;
    }
    if (f->vec4[2]) {
        if (f->packedVec42)
            size += n * 4;
        else
            size += n * 16;
    }
    if (f->uv[3]) {
        if (f->packedUv3)
            size += n * 4;
        else
            size += n * 8;
    }
    if (f->vec4[3]) {
        if (f->packedVec43)
            size += n * 4;
        else
            size += n * 16;
    }
    if (f->uv[4]) {
        if (f->packedUv4)
            size += n * 4;
        else
            size += n * 8;
    }
    if (f->vec4[4]) {
        if (f->packedVec44)
            size += n * 4;
        else
            size += n * 16;
    }
    if (f->extra[0])
        size += n * 4;
    if (f->extra[1])
        size += n * 4;
    if (f->extra[2])
        size += n * 4;
    return size;
}

// ---------------------------------------------------------------------------
// 007bbf90: fill the DIK remap table. Bit 0 keeps the right-hand modifiers apart;
// bit 1 maps the numeric keypad to the digit row, bit 2 to the navigation keys.

// @match 007bbf90 333 ?SetupKeyRemap@InputDevice@@ InputDevice::SetupKeyRemap
void InputDevice::SetupKeyRemap(unsigned int flags)
{
    if (!(flags & 1)) {
        keyRemap[DIK_RCONTROL] = DIK_LCONTROL;
        keyRemap[DIK_RMENU] = DIK_LMENU;
        keyRemap[DIK_RSHIFT] = DIK_LSHIFT;
        keyRemap[DIK_RWIN] = DIK_LWIN;
    }
    if ((flags & 2) || (flags & 4)) {
        keyRemap[DIK_SUBTRACT] = DIK_MINUS;
        keyRemap[DIK_NUMPADENTER] = DIK_RETURN;
        keyRemap[DIK_MULTIPLY] = DIK_8;
        keyRemap[DIK_ADD] = DIK_EQUALS;
        keyRemap[DIK_DIVIDE] = DIK_SLASH;
        keyRemap[DIK_DECIMAL] = DIK_APOSTROPHE;
    }
    if (flags & 2) {
        keyRemap[DIK_NUMPAD0] = DIK_0;
        keyRemap[DIK_NUMPAD1] = DIK_1;
        keyRemap[DIK_NUMPAD2] = DIK_2;
        keyRemap[DIK_NUMPAD3] = DIK_3;
        keyRemap[DIK_NUMPAD4] = DIK_4;
        keyRemap[DIK_NUMPAD5] = DIK_5;
        keyRemap[DIK_NUMPAD6] = DIK_6;
        keyRemap[DIK_NUMPAD7] = DIK_7;
        keyRemap[DIK_NUMPAD8] = DIK_8;
        keyRemap[DIK_NUMPAD9] = DIK_9;
    }
    if (flags & 4) {
        keyRemap[DIK_NUMPAD0] = DIK_INSERT;
        keyRemap[DIK_NUMPAD1] = DIK_END;
        keyRemap[DIK_NUMPAD2] = DIK_DOWN;
        keyRemap[DIK_NUMPAD3] = DIK_NEXT;
        keyRemap[DIK_NUMPAD4] = DIK_LEFT;
        keyRemap[DIK_NUMPAD5] = DIK_5;
        keyRemap[DIK_NUMPAD6] = DIK_RIGHT;
        keyRemap[DIK_NUMPAD7] = DIK_HOME;
        keyRemap[DIK_NUMPAD8] = DIK_UP;
        keyRemap[DIK_NUMPAD9] = DIK_PRIOR;
    }
}

// ---------------------------------------------------------------------------
// 009967e0: the next bound (key, button). In mask mode buttons 0-9 come from the
// key's mask, then button 28; the button 27 case after it can never be reached
// (sub is already 29), as in the game.

// Near (4 attempts): same blocks and length to within a byte; register allocation
// differs (cl keeps 10 in bl and pushes ebx; the game compares with immediates and
// keeps the mask pointer in edi). The int-returning IsBound gives the game's
// neg/sbb/neg; KeyMaskArray as a member object makes cl reload count as the game does.
// @near 009967e0 334 ?Next@BindingIter@@ BindingIter::Next
int BindingIter::Next(int *key, int *button)
{
    if (flags & 2) {
        for (; index < keys.count; index++) {
            if (!keys.IsBound(index))
                continue;
            while (sub < 10) {
                if (keys.HasButton(index, sub)) {
                    *key = index;
                    *button = sub;
                    sub++;
                    return 1;
                }
                sub++;
            }
            if (sub < 29) {
                *key = index;
                *button = 28;
                sub = 29;
                return 1;
            }
            if (sub < 28) {
                *key = index;
                *button = 27;
                sub = 28;
                return 1;
            }
            sub = 0;
        }
        return 0;
    }
    if (sub < listCount) {
        *key = list[sub].key;
        *button = list[sub].button;
        sub++;
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 007c3970: upload the dirty vertex and pixel shader constants in runs of
// consecutive registers, then clear the dirty state.

extern ShaderRenderer *g_renderer;              // 0107f838

// @match 007c3970 531 ?FlushShaderConstants@@ FlushShaderConstants
void FlushShaderConstants()
{
    ShaderRenderer *r = g_renderer;
    int i = r->vsDirtyMin;
    if (i <= r->vsDirtyMax) {
        int start = i;
        for (;;) {
            while (r->vsDirty.Test(i))
                i++;
            r->device->SetVertexShaderConstantF(start, r->vsConsts[start], i - start);
            if (i > r->vsDirtyMax)
                break;
            start = i;
            while (!r->vsDirty.Test(start))
                start++;
            i = start;
        }
        for (i = r->vsDirtyMin; i <= r->vsDirtyMax; i++)
            r->vsDirty.Clear(i);
        r->vsDirtyMin = 256;
        r->vsDirtyMax = 0;
    }
    i = r->psDirtyMin;
    if (i <= r->psDirtyMax) {
        int start = i;
        for (;;) {
            while (r->psDirty.Test(i))
                i++;
            r->device->SetPixelShaderConstantF(start, r->psConsts[start], i - start);
            if (i > r->psDirtyMax)
                break;
            start = i;
            while (!r->psDirty.Test(start))
                start++;
            i = start;
        }
        for (i = r->psDirtyMin; i <= r->psDirtyMax; i++)
            r->psDirty.Clear(i);
        r->psDirtyMin = 64;
        r->psDirtyMax = 0;
    }
}

// ---------------------------------------------------------------------------
// 00682a20: under the pool lock, release every pooled object marked dying, marking
// what it holds for release too; repeat while that marked anything.

extern GlobalLock g_poolLock;                   // 00ec83f8
extern RefPtr<PooledObj> g_pool[1800];          // 01098590

// Near (3 attempts): the EH frame and its /GS cookie (xor eax,esp / push eax) come out
// exactly as in the game, but after GlobalLock::Init cl jumps straight to
// EnterCriticalSection (it knows mode is -1) where the game re-reads mode: the
// 007a3b90 wall. Also: cl keeps 2 in ebp for the flag OR, the game keeps the
// InterlockedDecrement import in ebp, and the game has a dead add eax,8 after each
// flags |= 2. The unsigned short bitfield gives the game's shr/test for IsDying.
// @near 00682a20 427 ?ReleaseDyingObjects@@YAXXZ ReleaseDyingObjects
void ReleaseDyingObjects()
{
    LockGuard guard(&g_poolLock);
    bool any = true;
    while (any) {
        bool marked = false;
        any = false;
        for (int i = 0; i < 1800; i++) {
            PooledObj *o = g_pool[i].p;
            if (!o)
                continue;
            o->unk_1c = 0;
            o->unk_20 = 0;
            o->unk_24 = 0;
            o->unk_28 = 0;
            any = true;
            if (!o->IsDying())
                continue;
            for (int j = 0; j < o->attached.count; j++) {
                marked = true;
                o->attached.items[j]->flags |= 2;
            }
            for (int j = 0; j < o->linked.count; j++) {
                marked = true;
                o->linked.items[j]->flags |= 2;
            }
            g_pool[i].Reset();
        }
        if (!marked)
            break;
    }
}

// ---------------------------------------------------------------------------
// 009ae070: append the group's accepted nodes and their unused items to out;
// 0 when out is full.

// Near (4 attempts): 434 vs 437 bytes, same frame and blocks; cl holds group in edx
// and n in ecx where the game uses ecx / edx, and keeps k in edx instead of ebp.
// GroupSize / GroupBegin as helpers give the game's n == 0 test and the masked
// reload of the group start; an int node shortens it to 421.
// @near 009ae070 437 ?Gather@AdjGraph@@ AdjGraph::Gather
int AdjGraph::Gather(int group, GatherOut *out, int ctx)
{
    int n = GroupSize(group);
    if (n == 0)
        return 1;
    int base = GroupBegin(group);
    const unsigned short *nodes = &groupNodes[base];
    for (int k = 0; k < n; k++) {
        unsigned short node = nodes[k];
        if (node < numNodes && Accept(node, ctx)) {
            if (out->count >= out->maxCount)
                return 0;
            out->ids[out->count] = node;
            out->itemStarts[out->count] = out->total;
            out->itemCounts[out->count] = 0;
            int first = runStart[base + k];
            int count = runStart[base + k + 1] - first;
            int offset = itemBase[node];
            for (int m = 0; m < count; m++) {
                unsigned short item = runItems[first + m];
                int bit = offset + item;
                if (!(usedBits[bit >> 5] & (1 << (bit & 31)))) {
                    if (out->total >= out->maxItems)
                        return 0;
                    out->itemCounts[out->count]++;
                    out->items[out->total] = item;
                    out->total++;
                    usedBits[bit >> 5] |= 1 << (bit & 31);
                }
            }
            out->count++;
        }
    }
    return 1;
}
