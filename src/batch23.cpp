// Batch 23: functions of 100-400 bytes in plain modules, each started from tools\brief.py.
#include <math.h>
#include "types/Range.h"
#include "types/ProjCam.h"
#include "types/ProjOwner.h"
#include "types/Rec2b10Owner.h"
#include "types/LookupBlend.h"                  // (LookupSlot.h defines g_one, 00d1d5d4)
#include "types/Rec1c.h"
#include "types/SharedRef.h"
#include "types/BufPool.h"
#include "types/PackedRecSet.h"
#include "types/ReorderOwner.h"
#include "types/Vec2.h"

extern const float g_half;                      // 00d1d618 = 0.5f (named const of its module)

// @match 00981d80 135 ?Reset@LookupBlend@@ LookupBlend::Reset
void LookupBlend::Reset(Gen_0095e780 *owner)
{
    *this = LookupBlend();
    owner->slotB.Reset();
}

static const float g_keyEps = 1e-6f;           // 00d1f878 (named const of its module, like
                                                // g_mapEps 00d1f478)

// @match 00981c60 134 ?ApplyKey@Gen_0095e780@@ Gen_0095e780::ApplyKey
void Gen_0095e780::ApplyKey(const LookupKey *k, int both, int unused)
{
    float t;
    if (both)
        t = slotA.info->Evaluate(0.0f);
    else
        t = k->t;
    table->blender->Blend(slotA.key, t, slotA.v.z);
    if (both)
        table->blender->Blend(k->key, k->t, k->w + g_keyEps);
}

// @match 00972eb0 105 ?Swap@Rec1cSorter@@ Rec1cSorter::Swap
void Rec1cSorter::Swap(Rec1c *a, Rec1c *b)
{
    Rec1c t = *a;
    *a = *b;
    *b = t;
    t.name.Release();
}

// @match 00934ba0 106 ?ReadSharedString@Range@@ Range::ReadSharedString
void Range::ReadSharedString(SharedRef *s)
{
    int len;
    Read(&len, 4, 4);
    char *buf = s->GetBuffer(len);
    Read(buf, len, 1);
    s->FixLength();
}

// @match 0099fc60 194 ?Take@BufPool@@ BufPool::Take
void BufPool::Take(ApArray<unsigned char> *b, int n)
{
    if (b->capacity < n) {
        int bestDiff = 1000000000;
        int best = -1;
        for (int i = 0; i < 4; i++) {
            int cap = spare[i].capacity;
            if (cap >= n) {
                int d = cap - n;
                if (d < bestDiff) {
                    bestDiff = d;
                    best = i;
                }
            }
        }
        if (best != -1) {
            ApArray<unsigned char> &s = spare[best];
            unsigned char *d = b->data;
            b->data = s.data;
            s.data = d;
            int c = b->count;
            b->count = s.count;
            s.count = c;
            int cap = b->capacity;
            b->capacity = s.capacity;
            s.capacity = cap;
        }
    }
    b->Resize(n);
}

// @match 00954be0 225 ?Load@PackedRecSet@@ PackedRecSet::Load
void PackedRecSet::Load(Range *r)
{
    r->Read(&unk_00, 4, 4);
    r->Read(&unk_14, 4, 4);
    r->Read(&unk_18, 4, 4);
    PackedRecPos &pos = unk_04;
    r->Read(&pos.unk_00, 4, 4);
    r->Read(&pos.unk_04, sizeof(Vec3), 4);
    int n;
    r->Read(&n, 4, 4);
    for (int i = 0; i < n; i++) {
        PackedRec rec;
        rec.Load(r);
        ApArray<PackedRec> &list = recs;
        list.Insert(list.count, &rec, 1);
    }
}

// Instances of ReorderOwner::Permute (the element types are guesses from their sizes: the
// streams 00942110 reorders sit next to the mesh code).
// @match 00942090 114 ??$Permute@H@ReorderOwner@@ ReorderOwner::Permute<int>
template void ReorderOwner::Permute<int>(const ApArray<unsigned short> *, int *);

// @match 00941f70 128 ??$Permute@UVec2@@@ReorderOwner@@ ReorderOwner::Permute<Vec2>
template void ReorderOwner::Permute<Vec2>(const ApArray<unsigned short> *, Vec2 *);

// @match 0095cf30 101 ?Save@Rec2b10Owner@@ Rec2b10Owner::Save
void Rec2b10Owner::Save(Range *r)
{
    RangeChunk c;
    r->BeginChunk(0x3c0, &c);
    r->Write(unk_2b10, 16, 4);
    r->EndChunk(&c);
}

// Left-handed perspective matrix from the two fields of view (degrees) and the depth range
// (placeholder name).
// @match 009afdd0 161 ?BuildPerspective@@ BuildPerspective
void __fastcall BuildPerspective(const ProjCam *cam, Mat4 *m, float zn, float zf)
{
    float w = 1.0f / (float)tan(g_half * (cam->fovX * 0.017453292f));
    float h = 1.0f / (float)tan(g_half * (cam->fovY * 0.017453292f));
    m->SetZero();
    m->m[0][0] = w;
    m->m[1][1] = h;
    m->m[2][3] = g_one;
    float q = zf / (zf - zn);
    m->m[2][2] = q;
    m->m[3][2] = -q * zn;
}

// The same matrix (the same body as 009afdd0, written out: cl does not inline a helper of this
// size, also not a plain inline one) with the depth terms scaled.
// (near, parked: the game reloads +0x28 / +0x38 from memory for the scaling, ours keeps q and
// -q*zn in registers; __forceinline helper, a D3D-style union and reading the stored value
// back all keep them in registers. Scratch builds only.)
// 00955ad0 205 ProjOwner::GetProjection
void ProjOwner::GetProjection(const ProjCam *cam, float zn, float zf, Mat4 *out)
{
    float w = 1.0f / (float)tan(cam->fovX * 0.017453292f * g_half);
    float h = 1.0f / (float)tan(cam->fovY * 0.017453292f * g_half);
    out->SetZero();
    out->m[0][0] = w;
    out->m[1][1] = h;
    out->m[2][3] = g_one;
    float q = zf / (zf - zn);
    out->m[2][2] = q;
    out->m[3][2] = -q * zn;
    out->m[2][2] *= zScale;
    out->m[3][2] *= zScale;
}
