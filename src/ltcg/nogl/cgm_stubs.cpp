// Link stubs for src/ltcg/cgm_search_gl.cpp, compiled WITHOUT /GL (listed in
// src/ltcg/nogl.txt): cgmSEARCH slots not reconstructed yet. Not part of any comparison.
#include "../../types/harness/CgmRoots.h"
#include "../../types/cgmSEARCH_VLIST.h"

volatile int g_cgmStubSink;

int cgmSEARCH::Init(int count, int stride, char *data, int *order)  // 008eee70
{
    this->count = count;
    this->stride = stride;
    this->data = data;
    this->order = order;
    return 1;
}

int cgmSEARCH_ROOT::Compare(const void *rec, const void *key, float)
{
    return rec == key ? 0 : g_cgmStubSink;
}

int cgmSEARCH_VLIST::Init(int count, int stride, char *data, int *order)  // 008ef090
{
    dims = stride / 4;
    return cgmSEARCH::Init(count, stride, data, order);
}
