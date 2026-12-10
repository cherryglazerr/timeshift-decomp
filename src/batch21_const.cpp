// Batch 21: functions that load the module's named 1.0f (g_one, 00d1d5d4); kept apart from
// files with a 1.0f literal, which cl would fold it into (batch20).

static const float g_one = 1.0f;               // 00d1d5d4 (named const, as in batch18.cpp)
static const float g_minusOne = -1.0f;         // 00d1d620 (named const of its module)

#include <string.h>
#include "placement_new.h"
#include "types/RecentList.h"

// ---------------------------------------------------------------------------
// 0095f450: push {a, b, -1} to the front of the list (dropped when it is full); t is stored
// either way.

// @match 0095f450 127 ?Push@RecentList@@ RecentList::Push
void RecentList::Push(int a, float t, int b)
{
    RecentEntry e;
    e.unk_00 = a;
    e.unk_04 = b;
    e.unk_08 = g_minusOne;
    if (count < 4) {
        if (count)
            memmove(&entries[1], &entries[0], count * sizeof(RecentEntry));
        count++;
        new (&entries[0]) RecentEntry(e);
    }
    unk_34 = t;
}

// ---------------------------------------------------------------------------
// 00996ac0: take the bits of v under mask (down by shift), rescale them unless scale is 1, and
// shift the result up by outShift. Placeholder name.

// @match 00996ac0 102 ?RescaleBits@@ RescaleBits
unsigned int __fastcall RescaleBits(unsigned int v, unsigned int mask, int shift, int outShift,
                                    float scale)
{
    unsigned int f = (v & mask) >> shift;
    if (scale != g_one)
        f = (unsigned int)(f * scale);
    return f << outShift;
}
