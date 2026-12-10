#ifndef TYPES_NODENAME_H
#define TYPES_NODENAME_H

// What Gen_00d1e5d8 +0x9c points to per node: an object whose +0x18 is the node's name
// (slot 1 00925390 compares it). Placeholder name.
struct NodeName {
    int unk_00[6];                              // +0x00 unknown
    const char *name;                           // +0x18
};

#endif
