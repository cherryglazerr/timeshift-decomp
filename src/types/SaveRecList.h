#ifndef TYPES_SAVERECLIST_H
#define TYPES_SAVERECLIST_H
#include "SaveRec.h"
#include "Range.h"

// Five fields and an array of SaveRec, written to a Range by 00953a60. Class unknown (no
// vtable reaches the function).
struct SaveRecList {
    int unk_00;                                 // +0x00
    int unk_04;                                 // +0x04
    Vec3 unk_08;                                // +0x08
    int unk_14;                                 // +0x14
    int unk_18;                                 // +0x18
    SaveRec *recs;                              // +0x1c
    int count;                                  // +0x20
    void Save(Range *r);                        // 00953a60 (placeholder name)
};

#endif
