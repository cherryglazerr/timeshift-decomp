// batch14 (boilerplate sweep, second round), LTCG part: deleting destructors, the clone
// slots (operator new takes the size in eax) and vidOBJ_SPLIT's array release. These
// modules are /GL: the global operator delete is inlined and frees through 007f5290
// with the pointer in eax (src/ltcg/batch5b.cpp). The other methods are in
// src/batch14.cpp (built plain, also linked here without /GL).
#include "../types/snd_PLAYING_ITERATOR_IMPL.h"
#include "../types/snd_INFO_ITERATOR_IMPL.h"
#include "../types/cgmQUERY.h"
#include "../types/apLOG_CON_CB.h"
#include "../types/cfg_STORAGE_PC.h"
#include "../types/vidOBJ_SPLIT.h"
#include "../types/vidODQ_VERT.h"
#include "../types/vidODQ_SKIN_INDICES.h"
#include "../types/vidODQ_NORM.h"
#include "../types/vidODQ_VERT_COLOR.h"
#include "../types/harness/Batch14Roots.h"

// ---------------------------------------------------------------------------
// The allocator's operator new (007f4eb0, size in eax in the game). Stand-in body, not
// compared: it uses n before anything else and calls nothing outside the /GL build, and
// it is big enough not to be inlined.
static char g_b14Pool[0x10000];
volatile int g_b14PoolTop;
volatile int g_b14AllocStats[16];

void *operator new(size_t n)
{
    int size = (int)((n + 15) & ~15u);
    int top = g_b14PoolTop;
    g_b14PoolTop = (top + size) & 0xffff;
    for (int i = 0; i < 16; i++) {
        g_b14AllocStats[i] += size + i;
        if (g_b14AllocStats[i] > 1000)
            g_b14AllocStats[i] -= 1000;
        g_b14AllocStats[(i + 1) & 15] ^= g_b14AllocStats[i];
        g_b14AllocStats[(i + 7) & 15] += g_b14AllocStats[(i + 3) & 15];
    }
    return g_b14Pool + top;
}

// ---------------------------------------------------------------------------
// Deleting destructors of classes with inline or implicit destructors.

// @match 00787fa0 29 ??_GPLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::`scalar deleting destructor'
// @match 00787ed0 29 ??_GINFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::`scalar deleting destructor'
// (implicit destructors; store the snd::ITERATOR_IMPL vtable)

// @match 008f1c30 29 ??_GcgmQUERY@@ cgmQUERY::`scalar deleting destructor'
// (inline ~cgmQUERY)

// @match 00615110 37 ??_Gm3dSPL@@ m3dSPL::`scalar deleting destructor'
// (inline ~m3dSPL frees the keys)

// @match 007e6fa0 50 ??_GapLOG_CON_CB@@ apLOG_CON_CB::`scalar deleting destructor'
// (inline ~apLOG_CON_CB frees the buffer, then ~CONSOLE_CALLBACK releases the name)

// @match 007ec580 29 ??_GSTORAGE_PC@cfg@@ cfg::STORAGE_PC::`scalar deleting destructor'
// (implicit; stores the cfg::STORAGE vtable)

// @match 008f2cc0 85 ??_GcgmTANG_SPACE@@ cgmTANG_SPACE::`scalar deleting destructor'
// (inline ~cgmTANG_SPACE frees seven buffers)

// @match 007a14b0 29 ??_GvidODQ@@ vidODQ::`scalar deleting destructor'
// @match 007a1500 29 ??_GvidODQ_VERT@@ vidODQ_VERT::`scalar deleting destructor'
// @match 007a15c0 29 ??_GvidODQ_SKIN_INDICES@@ vidODQ_SKIN_INDICES::`scalar deleting destructor'
// @match 007a1620 29 ??_GvidODQ_NORM@@ vidODQ_NORM::`scalar deleting destructor'
// @match 007a1720 29 ??_GvidODQ_VERT_COLOR@@ vidODQ_VERT_COLOR::`scalar deleting destructor'
// (implicit destructors of the derived queries store the vidODQ vtable)

// ---------------------------------------------------------------------------
// Clone slots.

// @match 00787f40 35 ?vf04@PLAYING_ITERATOR_IMPL@snd@@ snd::PLAYING_ITERATOR_IMPL::vf04
snd::ITERATOR_IMPL *snd::PLAYING_ITERATOR_IMPL::vf04()
{
    return new PLAYING_ITERATOR_IMPL(*this);
}

// @match 00787e50 41 ?vf04@INFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::vf04
snd::ITERATOR_IMPL *snd::INFO_ITERATOR_IMPL::vf04()
{
    return new INFO_ITERATOR_IMPL(*this);
}

// ---------------------------------------------------------------------------
// vidOBJ_SPLIT (vtable 00db7cec)

// @match 0079d780 27 ?vf04@vidOBJ_SPLIT@@ vidOBJ_SPLIT::vf04
void vidOBJ_SPLIT::vf04()
{
    delete[] this;
}

// ---------------------------------------------------------------------------
// Harness.

volatile int g_b14Pick;

static snd::ITERATOR_IMPL *NewIter()
{
    if (g_b14Pick)
        return new snd::PLAYING_ITERATOR_IMPL;
    return new snd::INFO_ITERATOR_IMPL;
}

static vidODQ *NewOdq()
{
    switch (g_b14Pick) {
    case 0: return new vidODQ;
    case 1: return new vidODQ_VERT;
    case 2: return new vidODQ_SKIN_INDICES;
    case 3: return new vidODQ_NORM;
    }
    return new vidODQ_VERT_COLOR;
}

static cgmQUERY *NewQuery() { return new cgmQUERY; }
static m3dSPL *NewSpl() { return new m3dSPL_ROOT; }
static con::CONSOLE_CALLBACK *NewLog() { return new apLOG_CON_CB; }
static cfg::STORAGE *NewStorage() { return new cfg::STORAGE_PC; }
static cgmTANG_SPACE *NewTang() { return new cgmTANG_SPACE_ROOT; }
static rendOBJ_SPLIT *NewSplit() { return new vidOBJ_SPLIT[2]; }

snd::ITERATOR_IMPL *(*volatile g_b14NewIter)() = NewIter;
vidODQ *(*volatile g_b14NewOdq)() = NewOdq;
cgmQUERY *(*volatile g_b14NewQuery)() = NewQuery;
m3dSPL *(*volatile g_b14NewSpl)() = NewSpl;
con::CONSOLE_CALLBACK *(*volatile g_b14NewLog)() = NewLog;
cfg::STORAGE *(*volatile g_b14NewStorage)() = NewStorage;
cgmTANG_SPACE *(*volatile g_b14NewTang)() = NewTang;
rendOBJ_SPLIT *(*volatile g_b14NewSplit)() = NewSplit;

void LTCG_ROOTS_batch14_gl()
{
    snd::ITERATOR_IMPL *it = g_b14NewIter();
    delete it->vf04();
    delete it;
    delete g_b14NewOdq();
    delete g_b14NewQuery();
    delete g_b14NewSpl();
    delete g_b14NewLog();
    delete g_b14NewStorage();
    delete g_b14NewTang();
    g_b14NewSplit()->vf04();
}
