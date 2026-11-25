#ifndef TYPES_VIDSTREAM_TABLE_H
#define TYPES_VIDSTREAM_TABLE_H
#include "vidSTREAM.h"

// Counted array of vidSTREAM (vidVERTEX_LAYOUT +0x00).
struct vidSTREAM_TABLE {
    unsigned short count;                       // +0x00
    unsigned short unk_02;                      // +0x02
    vidSTREAM *items;                           // +0x04

    // index clamped to the count
    const vidSTREAM &At(int i) const
    {
        if (i > count)
            i = count;
        return items[i];
    }
};

#endif
