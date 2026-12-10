#ifndef TYPES_NODESET_H
#define TYPES_NODESET_H
#include "NodeItem.h"
#include "NodeSetInfo.h"
#include "NodeLink.h"

// Gen_00d1e5d8 +0xcc: items addressed through an index table (-1 = none). Placeholder name.
struct NodeSet {
    int unk_00[2];                              // +0x00 unknown
    NodeItem **items;                           // +0x08
    int unk_0c[2];                              // +0x0c unknown
    NodeLink **links;                           // +0x14 (entry index - 1; Gen_00d1e5d8 slot 25)
    int unk_18[2];                              // +0x18 unknown
    int *index;                                 // +0x20 (item index per entry, -1 = none)
    int unk_24[2];                              // +0x24 unknown
    NodeSetInfo *info;                          // +0x2c
};

#endif
