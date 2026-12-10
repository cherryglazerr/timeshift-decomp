#ifndef TYPES_VIDSTREAM_TABLE_H
#define TYPES_VIDSTREAM_TABLE_H
#include "vidSTREAM.h"

// Counted array of vidSTREAM (vidVERTEX_LAYOUT +0x00).
struct vidSTREAM_TABLE {
    unsigned short count;                       // +0x00
    unsigned short unk_02;                      // +0x02
    vidSTREAM *items;                           // +0x04

    // index clamped to 0..count (Rec1cSum::Set 00973960: `jg` to the count, else `setl / sub /
    // and`; the if/else-if form gives `jle / mov / jmp` and a `jge` branch instead)
    const vidSTREAM &At(int i) const
    {
        return items[i > count ? count : (i < 0 ? 0 : i)];
    }
};

#endif
