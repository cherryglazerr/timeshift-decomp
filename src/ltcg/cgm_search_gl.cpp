// cgmSEARCH (vtable 00dc8bbc) and cgmSEARCH_VLIST (00dc8c18): sorted index search. The
// module is /GL (operator new takes the size in eax, the free gets the pointer in eax).
// The float 0 that Find passes to Compare is loaded with fldz, as cl passes float
// constants on the stack; the module uses /arch:SSE (VLIST's Reset and Compare).
#include "../types/harness/CgmRoots.h"
#include "../types/cgmSEARCH_VLIST.h"

inline float FAbs(float f) { *(unsigned int *)&f &= 0x7fffffff; return f; }

// Near (batch13, 3 builds): after the free the game stores order = 0 before clearing
// flag bit 0; ours clears the flag first, whatever the source order (also as a bitfield).
// @near 006e4d30 54 ??_GcgmSEARCH@@ cgmSEARCH::`scalar deleting destructor'
cgmSEARCH::~cgmSEARCH()
{
    FreeOrder();
}

// @match 008ef060 41 ?Reset@cgmSEARCH@@ cgmSEARCH::Reset
void cgmSEARCH::Reset()
{
    if (flags & 1) {
        delete[] order;
        flags &= ~1;
    }
    order = 0;
    count = 0;
    stride = -1;
    data = 0;
}

// @match 008eef70 232 ?Find@cgmSEARCH@@ cgmSEARCH::Find
// Binary search for key. mode 0: the exact record or -1; mode -1: the last record
// below key; mode 1: the first record above it.
int cgmSEARCH::Find(const void *key, int mode)
{
    int hi = count - 1;
    int lo = 0;
    while (hi - lo >= 2) {
        int mid = (hi + lo) / 2;
        int c = Compare(Key(mid), key, 0.0f);
        if (mode == 0 || mode == -1) {
            if (c < 0)
                lo = mid;
            else
                hi = mid;
        } else if (mode == 1) {
            if (c > 0)
                hi = mid;
            else
                lo = mid;
        }
    }
    if (mode == 0) {
        if (Compare(Key(lo), key, 0.0f) == 0)
            return lo;
        if (Compare(Key(hi), key, 0.0f) != 0)
            return -1;
        return hi;
    }
    if (mode == -1)
        return lo;
    return hi;
}

// ---------------------------------------------------------------------------
// cgmSEARCH_VLIST

// @match 008ef230 89 ?Reset@cgmSEARCH_VLIST@@ cgmSEARCH_VLIST::Reset
void cgmSEARCH_VLIST::Reset()
{
    cgmSEARCH::Reset();
    eps = 0.0f;
    for (int i = 0; i < 8; i++)
        axis[i] = 0.0f;
}

// Near (batch13, 4 runs): identical but for the third product of the unrolled loop
// (game movss xmm1,[eax] / mulss xmm1,xmm4; ours movaps xmm1,xmm4 / mulss xmm1,[eax])
// and one address operand order ([ecx+eax] vs [eax+ecx]); 376 vs 380 bytes.
// @near 008ef290 380 ?Compare@cgmSEARCH_VLIST@@ cgmSEARCH_VLIST::Compare
// Compares the projections of rec and key on the axis; eps about 0 means this->eps.
int cgmSEARCH_VLIST::Compare(const void *rec, const void *key, float eps)
{
    if (FAbs(eps) < 1e-6f)
        eps = this->eps;
    const float *r = (const float *)rec;
    const float *k = (const float *)key;
    float a = 0.0f;
    float b = 0.0f;
    for (int i = 0; i < dims; i++) {
        a += r[i] * axis[i];
        b += k[i] * axis[i];
    }
    if (b - eps > a)
        return -1;
    if (a > b + eps)
        return 1;
    return 0;
}

// ---------------------------------------------------------------------------
// Harness: the game reaches these through the vtable.

cgmSEARCH *volatile g_cgmSearch;
cgmSEARCH *(*volatile g_makeCgmSearch)();
const void *volatile g_cgmKey;
volatile int g_cgmMode;

static cgmSEARCH *MakeCgmSearch()
{
    return new cgmSEARCH_ROOT;
}

static cgmSEARCH *MakeCgmVList()
{
    return new cgmSEARCH_VLIST;
}

cgmSEARCH *(*volatile g_makeCgmVList)() = MakeCgmVList;

void LTCG_ROOTS_cgm_search_gl()
{
    g_makeCgmSearch = MakeCgmSearch;
    cgmSEARCH *s = g_makeCgmSearch();
    g_cgmSearch = s;
    g_cgmSearch->Find(g_cgmKey, g_cgmMode);
    g_cgmSearch->Reset();
    delete g_cgmSearch;
    cgmSEARCH *v = g_makeCgmVList();
    v->Find(g_cgmKey, g_cgmMode);
    v->Reset();
    delete v;
}
