// batch14: boilerplate sweep, second round (15 classes), built without LTCG. The
// deleting destructors and the methods that allocate or free are in
// src/ltcg/batch14_gl.cpp; slots not reconstructed are in src/ltcg/nogl/batch14_stubs.cpp.
// This file is also linked into the LTCG build without /GL (src/ltcg/nogl.txt).
#include <string.h>
#include "types/snd_PLAYING_ITERATOR_IMPL.h"
#include "types/snd_INFO_ITERATOR_IMPL.h"
#include "types/sslDATA_TYPE_REFOBJ.h"
#include "types/cgmQUERY.h"
#include "types/d3dOCCLUSION_QUERY.h"
#include "types/m3dSPL.h"
#include "types/apLOG_CON_CB.h"
#include "types/cfg_STORAGE_PC.h"
#include "types/cgmTANG_SPACE.h"
#include "types/vidOBJ_SPLIT.h"
#include "types/vidODQ_VERT.h"
#include "types/vidODQ_SKIN_INDICES.h"
#include "types/vidODQ_NORM.h"
#include "types/vidODQ_VERT_COLOR.h"
#include "types/OdqSkinStream.h"
#include "types/ScratchProvider.h"

extern int (__fastcall *g_logPick)(int a);     // 010963ac
extern ScratchProvider *g_odqScratch;           // 00ecbdb0

// ---------------------------------------------------------------------------
// snd::PLAYING_ITERATOR_IMPL (vtable 00db7898)

namespace snd {

// @match 00787ef0 14 ?vf00@PLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::vf00
void PLAYING_ITERATOR_IMPL::vf00()
{
    if (node)
        node = node->next;
}

// @match 00787f00 9 ?vf01@PLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::vf01
bool PLAYING_ITERATOR_IMPL::vf01()
{
    return node == 0;
}

// @match 00787f10 5 ?GetInfo@PLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::GetInfo
bool PLAYING_ITERATOR_IMPL::GetInfo(SndInfo *)
{
    return false;
}

// @match 00787f20 11 ?vf03@PLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::vf03
SndInfoEntry *PLAYING_ITERATOR_IMPL::vf03()
{
    return &vf05()->info;
}

// @match 00787f30 6 ?vf05@PLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::vf05
SndPlaying *PLAYING_ITERATOR_IMPL::vf05()
{
    return node->data;
}

// ---------------------------------------------------------------------------
// snd::INFO_ITERATOR_IMPL (vtable 00db7878)

// @match 00787de0 20 ?vf00@INFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::vf00
void INFO_ITERATOR_IMPL::vf00()
{
    if (!vf01())
        index++;
}

// @match 00787e00 24 ?vf01@INFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::vf01
bool INFO_ITERATOR_IMPL::vf01()
{
    return index < 0 || index >= list->count;
}

// @match 00787e20 21 ?vf03@INFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::vf03
SndInfoEntry *INFO_ITERATOR_IMPL::vf03()
{
    return &list->data[index];
}

// @match 00787e40 3 ?vf05@INFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::vf05
SndPlaying *INFO_ITERATOR_IMPL::vf05()
{
    return 0;
}

}

// ---------------------------------------------------------------------------
// sslDATA_TYPE_REFOBJ (vtable 00d1a710)

// @match 009057c0 6 ?GetName@sslDATA_TYPE_REFOBJ@@ sslDATA_TYPE_REFOBJ::GetName
const char *sslDATA_TYPE_REFOBJ::GetName()
{
    return "object";
}

// @match 00905840 14 ?vf02@sslDATA_TYPE_REFOBJ@@ sslDATA_TYPE_REFOBJ::vf02
void sslDATA_TYPE_REFOBJ::vf02(void *p)
{
    RefValue *v = (RefValue *)p;
    v->ref = 0;
}

// @match 00905850 26 ?vf03@sslDATA_TYPE_REFOBJ@@ sslDATA_TYPE_REFOBJ::vf03
void sslDATA_TYPE_REFOBJ::vf03(void *dst, const void *src)
{
    RefValue *d = (RefValue *)dst;
    const RefValue *s = (const RefValue *)src;
    d->ref = s->ref;
    if (d->ref)
        d->ref->AddRef();
}

// @match 00905870 19 ?vf04@sslDATA_TYPE_REFOBJ@@ sslDATA_TYPE_REFOBJ::vf04
void sslDATA_TYPE_REFOBJ::vf04(void *p)
{
    RefValue *v = (RefValue *)p;
    if (v->ref)
        v->ref->Release();
}

// @match 009057d0 5 ?vf05@sslDATA_TYPE_REFOBJ@@ sslDATA_TYPE_REFOBJ::vf05
int sslDATA_TYPE_REFOBJ::vf05(int, int)
{
    return 0;
}

// @match 009057e0 5 ?vf06@sslDATA_TYPE_REFOBJ@@ sslDATA_TYPE_REFOBJ::vf06
int sslDATA_TYPE_REFOBJ::vf06(int, int)
{
    return 0;
}

// ---------------------------------------------------------------------------
// cgmQUERY (vtable 00dc8bfc)

// @match 008f1be0 8 ?vf00@cgmQUERY@@ cgmQUERY::vf00
int cgmQUERY::vf00(int, int) { return 1; }

// @match 008f1bd0 8 ?vf01@cgmQUERY@@ cgmQUERY::vf01
int cgmQUERY::vf01(int, int) { return 1; }

// @match 008f1bf0 8 ?vf02@cgmQUERY@@ cgmQUERY::vf02
int cgmQUERY::vf02(int, int) { return 1; }

// @match 008f1c00 8 ?vf03@cgmQUERY@@ cgmQUERY::vf03
int cgmQUERY::vf03(int, int) { return 1; }

// @match 008f1c10 8 ?vf04@cgmQUERY@@ cgmQUERY::vf04
int cgmQUERY::vf04(int, int) { return 1; }

// ---------------------------------------------------------------------------
// d3dOCCLUSION_QUERY (vtable 00dbaa50)

// @match 007c7d60 25 ?vf01@d3dOCCLUSION_QUERY@@ d3dOCCLUSION_QUERY::vf01
void d3dOCCLUSION_QUERY::vf01()
{
    if (query) {
        ready = 0;
        query->Issue(D3DISSUE_BEGIN);
    }
}

// @match 007c7d80 20 ?vf02@d3dOCCLUSION_QUERY@@ d3dOCCLUSION_QUERY::vf02
void d3dOCCLUSION_QUERY::vf02()
{
    if (query)
        query->Issue(D3DISSUE_END);
}

// @match 007c7da0 4 ?vf03@d3dOCCLUSION_QUERY@@ d3dOCCLUSION_QUERY::vf03
int d3dOCCLUSION_QUERY::vf03()
{
    return ready;
}

// @match 007c7db0 90 ?vf04@d3dOCCLUSION_QUERY@@ d3dOCCLUSION_QUERY::vf04
DWORD d3dOCCLUSION_QUERY::vf04()
{
    if (!query)
        return 0;
    if (!ready) {
        DWORD r = 0;
        long hr = query->GetData(&r, sizeof(r), 0);
        if (hr == 0) {
            result = r;
            ready = 1;
        } else if (hr < 0) {
            result = 0;
            ready = 1;
        }
    }
    return result;
}

// ---------------------------------------------------------------------------
// m3dSPL (vtable 00da794c)

// @match 006178e0 78 ?vf02@m3dSPL@@ m3dSPL::vf02
void m3dSPL::vf02(const float *a, const float *b, float t, float *out)
{
    for (int i = 0; i < dim; i++)
        out[i] = (b[i] - a[i]) * t + a[i];
}

// @match 00404450 28 ?vf03@m3dSPL@@ m3dSPL::vf03
void m3dSPL::vf03(float t, int a, int b)
{
    vf01(t, a, b);
}

// @match 00404470 5 ?vf04@m3dSPL@@ m3dSPL::vf04
float m3dSPL::vf04(int, int, int, int)
{
    return 0.0f;
}

// @match 00404480 5 ?vf05@m3dSPL@@ m3dSPL::vf05
int m3dSPL::vf05(int, int)
{
    return 0;
}

// ---------------------------------------------------------------------------
// apLOG_CON_CB (vtable 00dbc5c0)

// @match 007e71b0 86 ?vf05@apLOG_CON_CB@@ apLOG_CON_CB::vf05
// The base declares the slot with int parameters: a is the argument strings, d the
// output stream (may be null).
int apLOG_CON_CB::vf05(int a, int b, int, int d)
{
    const SharedRef *argv = (const SharedRef *)a;
    if (strcmp(argv->CStr(), "Pick") == 0) {
        int r = 0;
        if (g_logPick)
            r = g_logPick(b);
        Range *out = (Range *)d;
        if (out)
            out->WriteInt(r);
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// cfg::STORAGE_PC (vtable 00dbc750)

namespace cfg {

// @match 007ec5e0 31 ?vf01@STORAGE_PC@cfg@@ cfg::STORAGE_PC::vf01
int STORAGE_PC::vf01(Range *s, const SharedRef &name, int, int, int, int)
{
    if (!s)
        return 0;
    return s->WriteString(name.CStr());
}

// @match 007ec520 3 ?vf03@STORAGE_PC@cfg@@ cfg::STORAGE_PC::vf03
int STORAGE_PC::vf03() { return 0; }

// @match 007ec530 3 ?vf04@STORAGE_PC@cfg@@ cfg::STORAGE_PC::vf04
int STORAGE_PC::vf04() { return 0; }

}

// ---------------------------------------------------------------------------
// cgmTANG_SPACE (vtable 00dc8c30)

// @match 008f2950 5 ?vf05@cgmTANG_SPACE@@ cgmTANG_SPACE::vf05
int cgmTANG_SPACE::vf05(int, int) { return 0; }

// @match 008f2960 5 ?vf06@cgmTANG_SPACE@@ cgmTANG_SPACE::vf06
int cgmTANG_SPACE::vf06(int, int) { return 0; }

// @match 008f2970 5 ?vf07@cgmTANG_SPACE@@ cgmTANG_SPACE::vf07
int cgmTANG_SPACE::vf07(int) { return 0; }

// ---------------------------------------------------------------------------
// vidOBJ_SPLIT (vtable 00db7cec)

// @match 0079d760 8 ?vf01@vidOBJ_SPLIT@@ vidOBJ_SPLIT::vf01
int vidOBJ_SPLIT::vf01(int, int) { return 1; }

// @match 0079d770 1 ?vf02@vidOBJ_SPLIT@@ vidOBJ_SPLIT::vf02
void vidOBJ_SPLIT::vf02() {}

// ---------------------------------------------------------------------------
// vidODQ (vtable 00db7de8) and four derived queries

// @match 007a1480 3 ?vf00@vidODQ@@ vidODQ::vf00
void vidODQ::vf00(StampArg *) {}

// @match 007a1490 5 ?vf01@vidODQ@@ vidODQ::vf01
void *vidODQ::vf01(StampArg *, int) { return 0; }

// @match 007acd20 80 ?vf00@vidODQ_VERT@@ vidODQ_VERT::vf00
void vidODQ_VERT::vf00(StampArg *a)
{
    unk_14 = a->mesh->data->unk_8e;
    int n = a->value;
    unk_18 = n;
    value = n;
    flags &= ~(unsigned __int64)0x1000000;
    if (a->mesh && a->mesh->data->HasDynVert())
        flags |= 0x1000000;
}

// @match 007acd70 19 ?vf01@vidODQ_VERT@@ vidODQ_VERT::vf01
void *vidODQ_VERT::vf01(StampArg *a, int)
{
    return a->mesh->data->streams[ODQ_STREAM_VERT];
}

// @match 007ace20 76 ?vf00@vidODQ_SKIN_INDICES@@ vidODQ_SKIN_INDICES::vf00
void vidODQ_SKIN_INDICES::vf00(StampArg *a)
{
    int n;
    if (a->flags & 0x20) {
        unk_14 = 1;
        n = a->mesh->data->unk_8e * a->value;
    } else {
        unk_14 = a->mesh->data->unk_8e;
        n = a->value;
    }
    unk_18 = n;
    value = n;
}

// @match 007ace70 29 ?vf01@vidODQ_SKIN_INDICES@@ vidODQ_SKIN_INDICES::vf01
void *vidODQ_SKIN_INDICES::vf01(StampArg *a, int)
{
    OdqSkinStream *s = (OdqSkinStream *)a->mesh->data->streams[ODQ_STREAM_SKIN];
    void *p = s->unk_28;
    if (p == 0)
        p = s->unk_1c;
    return p;
}

// @match 007ace90 82 ?vf00@vidODQ_NORM@@ vidODQ_NORM::vf00
void vidODQ_NORM::vf00(StampArg *a)
{
    unk_14 = a->mesh->data->unk_8e;
    int n = a->value;
    unk_18 = n;
    value = n;
    flags &= ~(unsigned __int64)0x2000000;
    if (a->mesh && a->mesh->data->HasDynNorm())
        flags |= 0x2000000;
}

// @match 007acef0 59 ?vf01@vidODQ_NORM@@ vidODQ_NORM::vf01
void *vidODQ_NORM::vf01(StampArg *a, int)
{
    void *p = a->mesh->data->streams[ODQ_STREAM_NORM];
    if (p == 0) {
        a->FillNormals(g_odqScratch->GetBuffer());
        p = g_odqScratch->GetBuffer();
    }
    return p;
}

// @match 007acfc0 35 ?vf00@vidODQ_VERT_COLOR@@ vidODQ_VERT_COLOR::vf00
void vidODQ_VERT_COLOR::vf00(StampArg *a)
{
    unk_14 = a->mesh->data->unk_8e;
    int n = a->value;
    unk_18 = n;
    value = n;
}

// @match 007acff0 84 ?vf01@vidODQ_VERT_COLOR@@ vidODQ_VERT_COLOR::vf01
void *vidODQ_VERT_COLOR::vf01(StampArg *a, int)
{
    if (colorSet >= 0 && colorSet < ODQ_STREAM_COUNT)
        return a->mesh->data->streams[colorSet];
    memset(g_odqScratch->GetBuffer(), 0, a->value * 4);
    return g_odqScratch->GetBuffer();
}
