#ifndef TYPES_FLAGLIST_H
#define TYPES_FLAGLIST_H
#include "FlagListItem.h"
#include "Range.h"

// Owner of a pointer array whose items' bit 0 is saved as one byte each (0097aa30).
// Class unknown (no vtable reaches the function).
struct FlagList {
    int unk_00[13];                             // +0x00
    FlagListItem **items;                       // +0x34
    int count;                                  // +0x38
    void Save(Range *r);                        // 0097aa30 (placeholder name)
};

#endif
