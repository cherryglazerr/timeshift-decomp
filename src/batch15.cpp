// Batch 15: medium functions (150-400 bytes) in plain modules, each started from
// tools\brief.py.
#include "types/Vec3.h"
#include "types/gen/Gen_00d72f78.h"
#include "types/d3dDRIVER.h"
#include "types/txmD3D_TEX.h"
#include "types/ShaderRenderer.h"
#include "types/FloatBits.h"
#include "types/StreamSource.h"
#include "types/StreamCache.h"
#include "types/netDRV_GAMESPY.h"
#include "types/NetSession.h"
#include "types/NetJoinMsg.h"
#include "types/NetPeerMsg.h"
#include "types/d3dVBUF_MNG.h"
#include "types/gen/Gen_00d1fd0c.h"
#include "types/DataList.h"
#include "types/gen/Gen_00dad958.h"
#include "types/gen/Gen_0095e780.h"
#include "types/vidODQ_TREE_LEAF_TEX.h"
#include "types/StampArg.h"
#include "types/OdqMesh.h"
#include "types/LeafTexQuad.h"
#include <stddef.h>
#include <string.h>

extern ShaderRenderer *g_renderer;              // 0107f838
extern int g_frameCount;                        // 01096178 (frames begun by d3dDRIVER::vf21)
extern int g_firstFrame;                        // 0109617c (set when the first frame begins)
extern StreamCache g_streamCache[];             // 01082058 (last SetStreamSource per stream)
extern NetSession *g_netSession;                // 01096148
extern LeafTexQuad g_leafTexQuads[];           // 01036400 (filled by vidODQ_TREE_LEAF_TEX::vf01)
extern int g_vbLocks;                           // 010c32a0 (vertex buffer locks counted by d3dVBUF_MNG::vf03)
extern FloatBits g_depthBias;                   // 01082238 (last D3DRS_DEPTHBIAS sent)
extern FloatBits g_slopeScaleDepthBias;         // 0108223c (last D3DRS_SLOPESCALEDEPTHBIAS sent)

extern unsigned long g_rsZEnable;               // 01082118 (cached D3DRS_ZENABLE)
extern unsigned long g_rsZWriteEnable;          // 01082124 (cached D3DRS_ZWRITEENABLE)
extern unsigned long g_rsZFunc;                 // 0108213c (cached D3DRS_ZFUNC)
extern unsigned long g_rsValue;                 // 01082244 (value being set by CachedRenderState)

enum {
    D3DRS_ZENABLE = 7,
    D3DRS_ZWRITEENABLE = 14,
    D3DRS_ZFUNC = 23,
    D3DRS_SLOPESCALEDEPTHBIAS = 175,
    D3DRS_DEPTHBIAS = 195
};
enum { D3DCMP_ALWAYS = 8 };

// Set a render state unless the cache already holds the value.
inline void CachedRenderState(unsigned long &cache, int state, unsigned long value)
{
    g_rsValue = value;
    if (cache != value) {
        g_renderer->device->SetRenderState(state, value);
        cache = g_rsValue;
    }
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

// SAFE_RELEASE: release a COM pointer and clear it.
template <class T> inline void SafeRelease(T *&p)
{
    if (p) {
        p->Release();
        p = 0;
    }
}

extern Vec3 g_baseDir;                          // 01095f64
extern const float g_half;                      // 00d1d618 = 0.5f (named const of its module, not __real@3f000000)
extern float g_frameDt;                         // 00fcab74 (frame time step? scales per-frame changes)

// ---------------------------------------------------------------------------
// Gen_00d72f78 slot 150: push along the base direction scaled by the frame time, flag when
// the push exceeds the threshold at +0x430, decay +0x428 and clamp it to the limit.

// @match 004102e0 161 ?vf150@Gen_00d72f78@@ Gen_00d72f78::vf150
void Gen_00d72f78::vf150(float a, float limit)
{
    Vec3 v = g_baseDir;
    v.y = g_frameDt * a;
    vf148(&v, 0);
    if (a > unk_430)
        flags |= 0x40;
    unk_428 -= unk_428 * g_frameDt * 0.2f;
    if (unk_428 > limit)
        unk_428 = limit;
}

// ---------------------------------------------------------------------------
// d3dDRIVER slot 37: copy level 0 of src onto level 0 of dst with StretchRect.

// @match 0079c830 161 ?vf37@d3dDRIVER@@ d3dDRIVER::vf37
int d3dDRIVER::vf37(txmD3D_TEX *dst, txmD3D_TEX *src)
{
    IDirect3DSurface9 *s = 0;
    IDirect3DSurface9 *d = 0;
    src->tex->GetSurfaceLevel(0, &s);
    dst->tex->GetSurfaceLevel(0, &d);
    if (device->StretchRect(s, 0, d, 0, 0))
        return 0;
    SafeRelease(s);
    SafeRelease(d);
    return 1;
}

// ---------------------------------------------------------------------------
// d3dDRIVER slot 55: set the depth bias render states, skipping values already sent.

// @match 007c3c20 153 ?vf55@d3dDRIVER@@ d3dDRIVER::vf55
void d3dDRIVER::vf55(float bias, float slope)
{
    if (g_depthBias.u != F2DW(bias)) {
        g_renderer->device->SetRenderState(D3DRS_DEPTHBIAS, F2DW(bias));
        g_depthBias.f = bias;
    }
    if (g_slopeScaleDepthBias.u != F2DW(slope)) {
        g_renderer->device->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, F2DW(slope));
        g_slopeScaleDepthBias.f = slope;
    }
}

// ---------------------------------------------------------------------------
// d3dDRIVER slot 21: begin a frame (BeginScene once, frame counters, end-of-frame query).

// @match 0079bcb0 180 ?vf21@d3dDRIVER@@ d3dDRIVER::vf21
void d3dDRIVER::vf21()
{
    if (flags.IsActive()) {
        if (!flags.IsSceneBegun())
            device->BeginScene();
        if (g_frameCount == 0)
            g_firstFrame = 1;
        g_frameCount++;
        if (pendingReset) {
            vf50();
            pendingReset = 0;
        }
        if (frameQuery)
            frameQuery->Issue(D3DISSUE_END);
        prevCount[0] = count[0];
        prevCount[1] = count[1];
        count[1] = 0;
        count[0] = 0;
        flags.Set(0x4000000);
    }
}

// ---------------------------------------------------------------------------
// d3dDRIVER slot 62: bind a vertex stream, skipping a binding already sent.

// @match 007c33b0 189 ?vf62@d3dDRIVER@@ d3dDRIVER::vf62
void d3dDRIVER::vf62(int stream, StreamSource *src)
{
    if (stream < 0)
        return;
    if (src) {
        if (g_streamCache[stream].vb != src->buffer->vb || g_streamCache[stream].offset != src->offset ||
                g_streamCache[stream].stride != src->format->stride) {
            device->SetStreamSource(stream, src->buffer->vb, src->offset, src->format->stride);
            g_streamCache[stream].vb = src->buffer->vb;
            g_streamCache[stream].offset = src->offset;
            g_streamCache[stream].stride = src->format->stride;
        }
    } else {
        device->SetStreamSource(stream, 0, 0, 0);
        g_streamCache[stream].vb = 0;
    }
}

// ---------------------------------------------------------------------------
// d3dDRIVER slot 61: depth write, depth test and compare function, through the state cache.

// (near, parked: g_renderer in edx instead of eax in the ZENABLE=0 block, +1 byte)
// 007c3f10 310 ?vf61@d3dDRIVER@@ d3dDRIVER::vf61
void d3dDRIVER::vf61(int write, int test, int func)
{
    CachedRenderState(g_rsZWriteEnable, D3DRS_ZWRITEENABLE, write != 0);
    if (!test) {
        if (write) {
            CachedRenderState(g_rsZEnable, D3DRS_ZENABLE, 1);
            func = D3DCMP_ALWAYS;
        } else {
            CachedRenderState(g_rsZEnable, D3DRS_ZENABLE, 0);
            return;
        }
    } else {
        CachedRenderState(g_rsZEnable, D3DRS_ZENABLE, 1);
    }
    if (g_rsZFunc != (unsigned long)func) {
        g_renderer->device->SetRenderState(D3DRS_ZFUNC, func);
        g_rsZFunc = func;
    }
}

// ---------------------------------------------------------------------------
// netDRV_GAMESPY slot 87: authentication result for a peer.

// @match 00784ad0 161 ?vf87@netDRV_GAMESPY@@ netDRV_GAMESPY::vf87
void netDRV_GAMESPY::vf87(int peer, int ok)
{
    if (state == 2 || state == 1) {
        if (!ok) {
            if (peer == authPeer)
                Fail("UI_NET_ERR_FAILED_AUTH");
            else
                g_netSession->vf10(peer, "UI_NET_ERR_FAILED_AUTH");
            return;
        }
        if (peer != authPeer) {
            char msg = 2;
            g_netSession->vf18(peer, &msg, 1, 1, 6);
            return;
        }
        unk_8bc = 1;
        state = 2;
    }
}

// ---------------------------------------------------------------------------
// netDRV_GAMESPY_TRANSPORT slot 13: connect; fail unless in mode 2, else send the join message.

// (near, parked: identical except that cl saves ebx inside the main path, the game in the prologue)
// 007b3060 269 ?vf13@netDRV_GAMESPY_TRANSPORT@@ netDRV_GAMESPY_TRANSPORT::vf13
void netDRV_GAMESPY_TRANSPORT::vf13(NetConnectInfo *info)
{
    if (mode != 2) {
        Fail("UI_NET_ERR_FATAL");
        return;
    }
    netDRV::vf13(info);
    unk_48 = 0;
    if (vf15())
        return;
    unk_20c = 0;
    unk_218 = 0;
    NetJoinMsg msg;
    msg.hdr = vf44();
    msg.kind = info->peer->kind;
    msg.unk_10 = 0;
    msg.name[0] = 0;
    char to = 0;
    g_netSession->vf05(&to, 1, &msg, (int)(offsetof(NetJoinMsg, name) + strlen(msg.name) + 1));
}

// ---------------------------------------------------------------------------
// d3dVBUF_MNG slot 3: write data into a buffer at an offset (types 1-3).

// @match 007c2fd0 228 ?vf03@d3dVBUF_MNG@@ d3dVBUF_MNG::vf03
void d3dVBUF_MNG::vf03(int type, StreamBuffer *buf, int offset, int size, const void *data)
{
    if (g_renderer->device->TestCooperativeLevel())
        return;
    if (type == 3) {
        void *ptr;
        if (buf->vb->Lock(offset, size, &ptr, 0))
            return;
        buf->lockCount++;
        if (!(buf->flags & 2))
            g_vbLocks++;
        memcpy(ptr, data, size);
        buf->vb->Unlock();
    } else if (type == 1 || type == 2) {
        void *ptr;
        if (buf->vb->Lock(offset, size, &ptr, 0))
            return;
        memcpy(ptr, data, size);
        buf->vb->Unlock();
    }
}

// ---------------------------------------------------------------------------
// d3dVBUF_MNG slot 5: append data to the pool of a buffer type; returns its offset.

// @match 007c30c0 191 ?vf05@d3dVBUF_MNG@@ d3dVBUF_MNG::vf05
int d3dVBUF_MNG::vf05(int type, int size, const void *data, int)
{
    int i = type;
    if (type == 2)
        i = 1;
    StreamBuffer *b = pools[i];
    if (g_renderer->device->TestCooperativeLevel())
        return -1;
    b->pos = (b->pos + 15) & ~15;
    unsigned long lockFlags;
    if (b->pos + size < b->capacity) {
        lockFlags = D3DLOCK_NOOVERWRITE;
    } else {
        lockFlags = D3DLOCK_DISCARD;
        b->pos = 0;
    }
    if (type == 3 || type == 1) {
        void *ptr;
        if (b->vb->Lock(b->pos, size, &ptr, lockFlags))
            return -1;
        memcpy(ptr, data, size);
        b->vb->Unlock();
    }
    b->pos += size;
    return b->pos - size;
}

// ---------------------------------------------------------------------------
// netDRV_GAMESPY_TRANSPORT slot 38: forward a peer entry to its address as a NetPeerMsg.

// @match 007b3550 196 ?vf38@netDRV_GAMESPY_TRANSPORT@@ netDRV_GAMESPY_TRANSPORT::vf38
void netDRV_GAMESPY_TRANSPORT::vf38(int a0, NetPeerEntry *entry)
{
    netDRV::vf38(a0, entry);
    if (vf40())
        return;
    NetPeerMsg msg;
    msg.hdr = entry->hdr;
    msg.unk_10 = 0;
    msg.kind = entry->kind;
    msg.SetName(entry->name);
    g_netSession->vf06(&entry->addr, &msg, (int)(offsetof(NetPeerMsg, name) + strlen(msg.name) + 1));
    unk_90 = 1;
}

// ---------------------------------------------------------------------------
// Gen_00d1fd0c slot 1: compare two list values element by element; when an element type
// cannot compare (0x100), ask the other element's type and invert its answer.

// @match 009943b0 218 ?vf01@Gen_00d1fd0c@@ Gen_00d1fd0c::vf01
int Gen_00d1fd0c::vf01(DataValue *a, DataValue *b)
{
    if (b->type->vf02(6)) {
        const DataArray &x = ((DataList *)a->data)->elems;
        const DataArray &y = ((DataList *)b->data)->elems;
        int n = Min(x.count, y.count);
        for (int i = 0; i < n; i++) {
            DataValue *ea = &x.items[i];
            DataValue *eb = &y.items[i];
            int r = ea->type->vf01(ea, eb);
            if (r == 0x100) {
                r = eb->type->vf01(eb, ea);
                if (r == -1)
                    return 1;
                if (r == 1)
                    return -1;
            }
            if (r != 0)
                return r;
        }
        if (x.count > n)
            return 1;
        return y.count > n ? -1 : 0;
    }
    return 0x100;
}

// ---------------------------------------------------------------------------
// Gen_00dad958 slot 11: is the object within entry idx's radius plus half its own?

// @match 00953400 232 ?vf11@Gen_00dad958@@ Gen_00dad958::vf11
int Gen_00dad958::vf11(int idx, ProxObj *o)
{
    ProxWorld *w = world;
    if (idx >= w->firstOpen) {
        Vec3 p;
        o->GetPosition(&p);
        float dx = p.x - w->entries[idx].pos.x;
        float r = w->entries[idx].radius;
        float dy = p.y - w->entries[idx].pos.y;
        float dz = p.z - w->entries[idx].pos.z;
        r += o->GetRadius() * g_half;
        if (dz * dz + dy * dy + dx * dx < r * r)
            return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Gen_0095e780 slot 34: select the entry for key (-1: none) into slotA; slotB is reset.

// @match 00981fb0 325 ?vf34@Gen_0095e780@@ Gen_0095e780::vf34
void Gen_0095e780::vf34(int key, float t)
{
    vf12();
    if (key == -1) {
        slotA.Reset();
        slotB.Reset();
        return;
    }
    LookupInfo *info = table->Find(key);
    if (info && info->state != 2) {
        slotA.key = key;
        slotA.info = info;
        slotA.v.x = t;
        float f = info->Evaluate(t);
        slotA.v.y = f;
        slotA.v.z = f;
        slotA.v.w = g_one;
    }
    slotB.Reset();
}

// ---------------------------------------------------------------------------
// vidODQ_TREE_LEAF_TEX slot 1: texture coordinates of every leaf, one (u, v) per corner.

// (near, parked: the inlined vidSTREAM_TABLE::At(0) clamp is setge/sub/and in the game, cmov or a
// branch in ours, the batch8 vidPASS::vf01 wall; first load in eax instead of ecx)
// 007cacd0 167 ?vf01@vidODQ_TREE_LEAF_TEX@@ vidODQ_TREE_LEAF_TEX::vf01
void *vidODQ_TREE_LEAF_TEX::vf01(StampArg *a, int)
{
    LeafTexArray *t = a->mesh->data->streamTable->At(0).data->texels;
    for (int i = 0; i < t->count; i++) {
        g_leafTexQuads[i].uv[0] = t->items[i].u;
        g_leafTexQuads[i].uv[1] = t->items[i].v;
        g_leafTexQuads[i].uv[2] = t->items[i].u;
        g_leafTexQuads[i].uv[3] = t->items[i].v;
        g_leafTexQuads[i].uv[4] = t->items[i].u;
        g_leafTexQuads[i].uv[5] = t->items[i].v;
        g_leafTexQuads[i].uv[6] = t->items[i].u;
        g_leafTexQuads[i].uv[7] = t->items[i].v;
    }
    return g_leafTexQuads;
}

// ---------------------------------------------------------------------------
// txmD3D_TEX slot 17: fit a texture size to the device: powers of two unless the caps allow
// others (conditionally only without mips), the maximum size (256 if unknown), square if
// required. Returns 1 when the size changed.

// (near, parked: identical up to the size rounding; the game keeps h in ebp and reloads w, ours the
// reverse, +5 bytes)
// 007c5dc0 240 ?vf17@txmD3D_TEX@@ txmD3D_TEX::vf17
int txmD3D_TEX::vf17(int *w, int *h)
{
    unsigned int W = *w;
    unsigned int H = *h;
    ShaderRenderer *r = g_renderer;
    unsigned int caps = r->textureCaps;
    int anySize = !(caps & D3DPTEXTURECAPS_POW2);
    int conditional = (caps & D3DPTEXTURECAPS_POW2) && (caps & D3DPTEXTURECAPS_NONPOW2CONDITIONAL);
    if (!(anySize || conditional) || mips > 1) {
        W = 1;
        while (W < (unsigned int)*w)
            W += W;
        H = 1;
        while (H < (unsigned int)*h)
            H += H;
    }
    if (r->maxTextureWidth) {
        if (W >= r->maxTextureWidth)
            W = r->maxTextureWidth;
    } else if (W >= 0x100) {
        W = 0x100;
    }
    if (r->maxTextureHeight) {
        if (H >= r->maxTextureHeight)
            H = r->maxTextureHeight;
    } else if (H >= 0x100) {
        H = 0x100;
    }
    if (caps & D3DPTEXTURECAPS_SQUAREONLY) {
        if (W >= H)
            W = H;
        else
            H = W;
    }
    if (W == (unsigned int)*w && H == (unsigned int)*h)
        return 0;
    *w = W;
    *h = H;
    return 1;
}

// ---------------------------------------------------------------------------
// vidDRIVER slot 8: select entry index with an argument and 64-bit flags; features the
// driver lacks are cleared from the flags. Returns 0 when refused.

// @match 0076fcd0 245 ?vf08@vidDRIVER@@ vidDRIVER::vf08
int vidDRIVER::vf08(int index, int arg, __int64 flags)
{
    VtxEntry *e = (VtxEntry *)(entries + index * entrySize);
    if (flags > 0x100000000i64)
        return 0;
    if (this->flags.IsActive())
        return 0;
    if (curEntry == e && curArg == arg && ((curEntry->flags ^ flags) & 0xffffffffu) == 0)
        return 1;
    if (this->flags.Bit25() && !this->flags.Bit8())
        return 0;
    if ((flags & 8) && !this->flags.Bit9())
        flags &= ~8;
    if ((flags & 0x2000000) && !this->flags.Bit4())
        flags &= ~0x2000000;
    e->flags = flags;
    curEntry = e;
    curArg = arg;
    pendingReset = 1;
    this->flags.Set(0x2000000);
    return 1;
}
