#ifndef TYPES_REC2B10OWNER_H
#define TYPES_REC2B10OWNER_H
#include "Range.h"

// A large object that saves 16 bytes from +0x2b10 as chunk 0x3c0 (0095cf30, caller 009a9930).
// Placeholder name.
struct Rec2b10Owner {
    int unk_00[2756];                           // +0x00 unknown
    int unk_2b10[4];                            // +0x2b10
    void Save(Range *r);                        // 0095cf30 (placeholder name)
};

#endif
