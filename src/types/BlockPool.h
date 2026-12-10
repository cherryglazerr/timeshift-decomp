#ifndef TYPES_BLOCKPOOL_H
#define TYPES_BLOCKPOOL_H
#include "ApArray.h"

// PLACEHOLDER: a link of BlockPool's chain (+0x10): unlinked and cleared by Reset.
struct BlockPoolLink {
    int unk_00;                                 // +0x00
    BlockPoolLink *next;                        // +0x04
};

// PLACEHOLDER: an unknown class (no vtable reference) owning blocks allocated with new[]
// (+0x04) and a chain of links (+0x10). Reset 009b98b0 empties both.
struct BlockPool {
    int unk_00;                                 // +0x00
    ApArray<unsigned char *> blocks;            // +0x04
    BlockPoolLink *chain;                       // +0x10

    void Reset();                               // 009b98b0 (placeholder name)
};

#endif
