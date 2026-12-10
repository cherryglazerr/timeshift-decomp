#ifndef TYPES_RECSETOWNER_H
#define TYPES_RECSETOWNER_H
#include "PackedRecSet.h"

// PLACEHOLDER: an unknown class (no vtable reference) that creates its PackedRecSet (+0x9c) on
// first use (009519c0).
struct RecSetOwner {
    int unk_00[39];
    PackedRecSet *recSet;                       // +0x9c

    void Use(PackedRecSrc *src);                // 009519c0 (placeholder name)
};

#endif
