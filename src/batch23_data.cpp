// Batch 23: a data-system value comparison on its own (its module's named 1e-6f must not share a
// file with batch23.cpp's g_keyEps, which has the same value).
#include "types/DataValue.h"
#include "types/FloatBits.h"
#include "types/gen/Gen_00d1fcac.h"

static const float g_cmpEps = 1e-6f;           // 00d1fe54 (named const of its module)

// @match 00993b40 149 ?vf01@Gen_00d1fcac@@ Gen_00d1fcac::vf01
int Gen_00d1fcac::vf01(DataValue *a, DataValue *b)
{
    float av = DW2F((unsigned long)a->data);
    if (!b->type->vf02(2) && !b->type->vf02(1))
        return 0x100;
    float bv;
    if (b->type->vf02(2))
        bv = DW2F((unsigned long)b->data);
    else
        bv = (float)(int)b->data;
    float d = av - bv;
    if (d <= -1e-6f)
        return -1;
    if (d >= g_cmpEps)
        return 1;
    return 0;
}
