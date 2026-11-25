#ifndef TYPES_VIDDEFINE_SET_H
#define TYPES_VIDDEFINE_SET_H
#include "vidDEFINE.h"
#include "vidDEFINE_BITS.h"

// The shader defines of a pass (0x630 bytes, vidPASS +0x04): 192 named defines and two
// 192-bit masks of the defines each shader stage compiles with.
// Constructor 007a6030 (LTCG: this in esi), assignment 007a7390 (LTCG: this in eax,
// source in esi).
struct vidDEFINE_SET {
    vidDEFINE defs[192];                        // +0x000
    vidDEFINE_BITS vsMask;                      // +0x600
    vidDEFINE_BITS psMask;                      // +0x618

    vidDEFINE_SET();                            // 007a6030

    void Add(int id, const char *name, int kind)
    {
        defs[id].name = name;
        defs[id].kind = kind;
        if (kind & VIDDEF_VS)
            vsMask.w[id >> 5] |= 1 << (id & 31);
        if (kind & VIDDEF_PS)
            psMask.w[id >> 5] |= 1 << (id & 31);
    }
};

#endif
