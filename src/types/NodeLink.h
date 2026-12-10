#ifndef TYPES_NODELINK_H
#define TYPES_NODELINK_H
#include "NodeTarget.h"

// An entry of NodeSet::links (+0x14), reached with the entry's index - 1 (Gen_00d1e5d8 slot 25,
// 00925170). Placeholder name; members only as far as used.
struct NodeLink {
    int unk_00[3];                              // +0x00 unknown
    NodeTarget *target;                         // +0x0c
};

#endif
