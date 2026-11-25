// Link stubs for src/ltcg/batch14_gl.cpp and src/batch14.cpp, compiled WITHOUT /GL
// (listed in src/ltcg/nogl.txt): callees and slots of the batch14 classes that are not
// reconstructed, so that the vtables link. Not part of any comparison.
#include "../../types/snd_INFO_ITERATOR_IMPL.h"
#include "../../types/RefObj.h"
#include "../../types/Range.h"
#include "../../types/StampArg.h"
#include "../../types/ScratchProvider.h"
#include "../../types/apLOG_CON_CB.h"
#include "../../types/cfg_STORAGE_PC.h"
#include "../../types/vidOBJ_SPLIT.h"
#include "../../types/harness/Batch14Roots.h"

volatile int g_b14Sink;

int (__fastcall *g_logPick)(int a);             // 010963ac
ScratchProvider *g_odqScratch;                  // 00ecbdb0

void RefObj::AddRef() { g_b14Sink = refs + 1; }
void RefObj::Release() { g_b14Sink = refs - 1; }
void Range::Write(const void *, int size, int align) { g_b14Sink = size + align; }
int Range::WriteString(const char *s) { return s != 0; }
void StampArg::FillNormals(void *dst) { g_b14Sink = dst != 0; }

bool snd::INFO_ITERATOR_IMPL::GetInfo(int a) { return a == g_b14Sink; }

void apLOG_CON_CB::vf01() { g_b14Sink = 1401; }
void apLOG_CON_CB::vf02() { g_b14Sink = 1402; }

void cfg::STORAGE_PC::vf02() { g_b14Sink = 1403; }

void m3dSPL_ROOT::vf01(float, int a, int b) { g_b14Sink = a + b; }

void cgmTANG_SPACE_ROOT::vf00() { g_b14Sink = 1410; }
void cgmTANG_SPACE_ROOT::vf01() { g_b14Sink = 1411; }
void cgmTANG_SPACE_ROOT::vf02() { g_b14Sink = 1412; }
void cgmTANG_SPACE_ROOT::vf03() { g_b14Sink = 1413; }
void cgmTANG_SPACE_ROOT::vf04() { g_b14Sink = 1414; }

void rendOBJ_SPLIT::vf04() { g_b14Sink = 1420; }
vidOBJ_SPLIT::~vidOBJ_SPLIT() { g_b14Sink = 1421; }
void vidOBJ_SPLIT::vf03() { g_b14Sink = 1422; }
