#ifndef TYPES_PACKEDRECSET_H
#define TYPES_PACKEDRECSET_H
#include "Vec3.h"
#include "PackedRec.h"
#include "ApArray.h"

struct Range;

// Five header fields and a list of PackedRec, read from a stream by Load (00954be0, caller
// 00951a30). Placeholder name; the records are appended through Insert 00954200.
struct PackedRecSet {
    int unk_00;                                 // +0x00
    PackedRecPos unk_04;                        // +0x04 (read through one pointer, as in
                                                // PackedRec::Load)
    int unk_14;                                 // +0x14
    int unk_18;                                 // +0x18
    ApArray<PackedRec> recs;                    // +0x1c
    void Load(Range *r);                        // 00954be0 (placeholder name)
};

#endif
