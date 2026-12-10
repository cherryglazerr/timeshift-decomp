#ifndef TYPES_BLOCKPOOL2_H
#define TYPES_BLOCKPOOL2_H
#include "ApArray.h"

// PLACEHOLDER: a link of BlockPool2's chain (+0x10); the link field comes first here (BlockPool's
// links have it at +0x04).
struct BlockPool2Link {
    BlockPool2Link *next;                       // +0x00
    int unk_04;                                 // +0x04
};

// PLACEHOLDER: an unknown class with BlockPool's layout (blocks from new[] at +0x04, a chain at
// +0x10); Reset 00947f20 has BlockPool::Reset's body (009b98b0).
struct BlockPool2 {
    int unk_00;                                 // +0x00
    ApArray<unsigned char *> blocks;            // +0x04
    BlockPool2Link *chain;                      // +0x10

    void Reset();                               // 00947f20 (placeholder name)
};

#endif
