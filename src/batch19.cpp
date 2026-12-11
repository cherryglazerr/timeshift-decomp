// Batch 19: functions of 100-300 bytes in plain modules, each started from tools\brief.py.
#include "types/vidODQ_FACE_IDX.h"
#include "types/vidODQ_SKIN_WEIGHT.h"
#include "types/vidODQ_TANGENT.h"
#include "types/vidODQ_TEX.h"
#include "types/OdqSkinStream.h"
#include "types/ScratchProvider.h"
#include <string.h>
#include "types/L.h"
#include "ap_alloc.h"
#include "types/d3dDRIVER.h"
#include "types/ShaderRenderer.h"
#include "types/D3DRENDERSTATETYPE.h"
#include "types/m3dSPHERE.h"

extern ScratchProvider *g_odqScratch;           // 00ecbdb0
extern ShaderRenderer *g_renderer;              // 0107f838
extern unsigned long g_rsFillMode;              // 0108211c (cached D3DRS_FILLMODE)
extern unsigned long g_rsColorWriteEnable;      // 01082218 (cached D3DRS_COLORWRITEENABLE)

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// D3DRS_COLORWRITEENABLE through the cache (one call per mask in d3dDRIVER::vf54 007c3b90;
// cl merges the three non-zero masks into one tail and keeps the zero mask apart, as the game).
inline void SetColorWrite(unsigned long mask)
{
    if (g_rsColorWriteEnable != mask) {
        g_renderer->device->SetRenderState(D3DRS_COLORWRITEENABLE, mask);
        g_rsColorWriteEnable = mask;
    }
}

// ---------------------------------------------------------------------------
// vidODQ_* queries (vtables 00db7e08 ... 00db84a0), next to batch14's

// Near (1 counted run, 8 scratch variants): same instructions, register roles differ
// (the game keeps b in ebx and the buffer in edi, cl b in edi and the buffer in eax).
// (near, parked) 007acca0 114 ?vf01@vidODQ_FACE_IDX@@ vidODQ_FACE_IDX::vf01
void *vidODQ_FACE_IDX::vf01(StampArg *a, int b)
{
    if (b == 0)
        return a->mesh->data->indices;
    unsigned short *buf = (unsigned short *)g_odqScratch->GetBuffer();
    for (int i = 0; i != a->faceCount * 3; i++)
        buf[i] = (unsigned short)(a->mesh->data->indices[i] + a->value * b);
    return buf;
}

// @match 007acd90 112 ?vf00@vidODQ_SKIN_WEIGHT@@ vidODQ_SKIN_WEIGHT::vf00
void vidODQ_SKIN_WEIGHT::vf00(StampArg *a)
{
    int n;
    if (a->flags & 0x20) {
        unk_14 = 1;
        n = a->mesh->data->unk_8e * a->value;
    } else {
        unk_14 = a->mesh->data->unk_8e;
        n = a->value;
    }
    unk_18 = value = n;
    flags &= ~(unsigned __int64)0x80000000;
    OdqSkinStream *s = (OdqSkinStream *)a->mesh->data->streams[ODQ_STREAM_SKIN];
    if (s->flags & 1)
        flags |= 0x80000000;
}

// @match 007acf30 101 ?vf00@vidODQ_TANGENT@@ vidODQ_TANGENT::vf00
void vidODQ_TANGENT::vf00(StampArg *a)
{
    unk_14 = a->mesh->data->unk_8e;
    int n = a->value;
    unk_18 = n;
    value = n;
    flags &= ~(unsigned __int64)0x4000000;
    if (a->HasStream(0x80 << tangentSet))
        flags |= 0x4000000;
}

// @match 007ad050 149 ?vf00@vidODQ_TEX@@ vidODQ_TEX::vf00
void vidODQ_TEX::vf00(StampArg *a)
{
    unk_14 = a->mesh->data->unk_8e;
    int n = a->value;
    unk_18 = n;
    value = n;
    flags &= ~(unsigned __int64)0x100000000;
    if (a->HasStream(4 << texSet)) {
        flags |= 0x100000000;
        if (texSet >= 0 && texSet < 20)
            texScale = (float)a->mesh->data->unk_78[texSet];
    } else {
        texScale = 1.0f;
    }
}

// ---------------------------------------------------------------------------
// L resize/share functions next to batch17/18's L::ResizeRow and L::ShareRow4

// @match 00984920 127 ?ResizeA4@L@@ L::ResizeA4
int L::ResizeA4(int n)
{
    if (!p)
        return 0;
    ResItem **old = p->handle;
    ResItem **a = (ResItem **)apRealloc(old, n * 4, 0, 0);
    if (!a && n > 0)
        return 0;
    if (n > p->count)
        memset(a + p->count, 0, (n - p->count) * 4);
    p->handle = a;
    return 1;
}

// @match 00984ea0 147 ?ResizeRow3@L@@ L::ResizeRow3
int L::ResizeRow3(int n)
{
    if (!p)
        return 0;
    int stride = 12;
    if (p->q->IsFormat0())
        stride = 8;
    int *old = p->q->rows[3];
    char *row = (char *)apRealloc(old, stride * n, 0, 0);
    if (!row && n > 0)
        return 0;
    if (n > unk_14)
        memset(row + unk_14 * stride, 0, (n - unk_14) * stride);
    Touch();
    p->q->rows[3] = (int *)row;
    unk_14 = n;
    return 1;
}

// @match 00985090 180 ?ShareRow3@L@@ L::ShareRow3
int L::ShareRow3(L *src, int n)
{
    if (!p || !src->p || IsBit1() || !src->p->q->rows[3])
        return 0;
    Touch();
    int stride = 12;
    if (TestFormat(1))
        stride = 8;
    int count = unk_14;
    ReleaseData();
    int *base = src->p->q->rows[3];
    Touch();
    p->q->rows[3] = (int *)((char *)base + stride * n);
    unk_14 = count;
    flags.Set(2);
    p->slots[0].Set((int)src, stride * n);
    return 1;
}

// @match 00985150 141 ?ResizeFaces@L@@ L::ResizeFaces
int L::ResizeFaces(int n)
{
    if (!p)
        return 0;
    unsigned short *old = p->q->indices;
    unsigned short *a = (unsigned short *)apRealloc(old, n * 6, 0, 0);
    if (!a && n > 0)
        return 0;
    Touch();
    p->q->indices = a;
    int cnt = unk_10;
    unk_10 = n;
    if (n > cnt)
        memset(p->q->indices + cnt * 3, 0, (n - cnt) * 6);
    return 1;
}

// @match 00985870 114 ?ResizeRow4@L@@ L::ResizeRow4
int L::ResizeRow4(int n)
{
    if (!p)
        return 0;
    int stride = 12;
    if (p->q->IsFormat1())
        stride = 4;
    int *old = p->q->rows[4];
    int *row = (int *)apRealloc(old, stride * n, 0, 0);
    if (!row && n > 0)
        return 0;
    Touch();
    p->q->rows[4] = row;
    return 1;
}

// @match 00985b00 128 ?ResizeRow5@L@@ L::ResizeRow5
int L::ResizeRow5(unsigned int i, int n)
{
    if (!p)
        return 0;
    int stride = 16;
    if (p->q->HasFormat(0x80 << i))
        stride = 4;
    int *old = p->q->rows[5 + i];
    int *row = (int *)apRealloc(old, stride * n, 0, 0);
    if (!row && n > 0)
        return 0;
    Touch();
    p->q->rows[5 + i] = row;
    return 1;
}

// @match 00984fe0 174 ?UnshareRow3@L@@ L::UnshareRow3
int L::UnshareRow3()
{
    if (!p)
        return 0;
    if (!IsBit1())
        return 1;
    Touch();
    flags.Clear(2);
    int *shared = p->q->rows[3];
    if (shared) {
        Touch();
        p->q->rows[3] = 0;
        if (!ResizeRow3(unk_14))
            return 0;
        int stride = 12;
        if (TestFormat(1))
            stride = 8;
        memcpy(p->q->rows[3], shared, unk_14 * stride);
    }
    p->slots[0].Reset();
    return 1;
}

// @match 00985990 178 ?UnshareRow4@L@@ L::UnshareRow4
int L::UnshareRow4()
{
    if (!p)
        return 0;
    if (!IsBit4())
        return 1;
    Touch();
    flags.Clear(0x10);
    int *shared = p->q->rows[4];
    if (shared) {
        Touch();
        p->q->rows[4] = 0;
        if (!ResizeRow4(unk_14))
            return 0;
        int stride = 12;
        if (TestFormat(2))
            stride = 4;
        memcpy(p->q->rows[4], shared, unk_14 * stride);
    }
    p->slots[1].Reset();
    return 1;
}

// @match 00985c30 208 ?UnshareRow5@L@@ L::UnshareRow5
int L::UnshareRow5(unsigned int i)
{
    if (!p)
        return 0;
    if (!(flags.bits & (0x100000 << i)))
        return 1;
    Touch();
    flags.Clear(0x100000 << i);
    int *shared = p->q->rows[5 + i];
    if (shared) {
        Touch();
        p->q->rows[5 + i] = 0;
        if (!ResizeRow5(i, unk_14))
            return 0;
        int stride = 16;
        if (TestFormat(0x80 << i))
            stride = 4;
        memcpy(p->q->rows[5 + i], shared, unk_14 * stride);
    }
    p->slots[10 + i].Reset();
    return 1;
}

// @match 00985d00 180 ?ShareRow5@L@@ L::ShareRow5
int L::ShareRow5(unsigned int i, L *src, int n)
{
    unsigned int mask;
    if (!p || !src->p || (flags.bits & (mask = 0x100000 << i)) || !src->p->q->rows[5 + i])
        return 0;
    Touch();
    int stride = 16;
    if (TestFormat(0x80 << i))
        stride = 4;
    ReleaseRow5(i);
    SetRow5(i, (int *)((char *)src->p->q->rows[5 + i] + stride * n));
    flags.Set(mask);
    p->slots[10 + i].Set((int)src, stride * n);
    return 1;
}

// @match 009853d0 216 ?ShareBuf@L@@ L::ShareBuf
int L::ShareBuf(unsigned int i, L *src, int n)
{
    unsigned int mask;
    if (!p || !src->p || (flags.bits & (mask = 0x8000 << i)) || !src->p->q->bufs[i])
        return 0;
    Touch();
    int stride = 8;
    if (TestFormat(4 << i))
        stride = 4;
    ReleaseBuf(i);
    SetBuf(i, (char *)src->p->q->bufs[i] + stride * n);
    p->q->unk_78[i] = src->p->q->unk_78[i];
    flags.Set(mask);
    p->slots[5 + i].Set((int)src, stride * n);
    return 1;
}

// 00985dc0: resize block i (0-4) to n entries of 8 or 4 bytes; n == 0 releases it. A new
// block is cleared for stride * n - unk_14 bytes (so in the game).

// @match 00985dc0 241 ?ResizeBuf@L@@ L::ResizeBuf
int L::ResizeBuf(unsigned int i, int n)
{
    ResHolder *pp = p;
    if (pp) {
        if (i <= 4) {
            if (n == 0) {
                ReleaseBuf(i);
            } else {
                int stride = 8;
                if (TestFormat(4 << i))
                    stride = 4;
                void *old = pp->q->bufs[i];
                int fresh = old == 0;
                int size = stride * n;
                char *buf = (char *)apRealloc(old, size, 0, 0);
                if (!buf && n > 0)
                    return 0;
                if (fresh)
                    memset(buf, 0, size - unk_14);
                else if (n > unk_14)
                    memset(buf + unk_14 * stride, 0, (n - unk_14) * stride);
                SetBuf(i, buf);
            }
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// d3dDRIVER render-state slots next to batch15's vf55

// @match 007c3b90 139 ?vf54@d3dDRIVER@@ d3dDRIVER::vf54
void d3dDRIVER::vf54(int color, int alpha)
{
    if (color) {
        if (alpha)
            SetColorWrite(0xf);
        else
            SetColorWrite(7);
    } else if (alpha) {
        SetColorWrite(8);
    } else {
        SetColorWrite(0);
    }
}

// @match 007c7ee0 109 ?vf68@d3dDRIVER@@ d3dDRIVER::vf68
void d3dDRIVER::vf68(vidOCCLUSION_QUERY *q)
{
    for (int i = 0; i != queries.count; i++) {
        if (queries.data[i] == q) {
            queries.RemoveAt(i);
            delete q;
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// m3dSPHERE slot 13: side of the plane (point p, normal n): 0 when the sphere touches it,
// 1 behind it, -1 in front.

// @match 006314d0 124 ?vf13@m3dSPHERE@@ m3dSPHERE::vf13
int m3dSPHERE::vf13(const Vec3 *p, const Vec3 *n)
{
    float d = n->Dot(center - *p);
    if (radius >= FAbs(d))
        return 0;
    if (d < 0.0f)
        return 1;
    return -1;
}

// @match 007c3cf0 103 ?vf56@d3dDRIVER@@ d3dDRIVER::vf56
void d3dDRIVER::vf56(int wireframe)
{
    if (wireframe) {
        if (g_rsFillMode != D3DFILL_WIREFRAME) {
            g_renderer->device->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
            g_rsFillMode = D3DFILL_WIREFRAME;
        }
    } else if (g_rsFillMode != D3DFILL_SOLID) {
        g_renderer->device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
        g_rsFillMode = D3DFILL_SOLID;
    }
}
