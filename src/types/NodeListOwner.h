#ifndef TYPES_NODELISTOWNER_H
#define TYPES_NODELISTOWNER_H
#include "NodeList.h"

// PLACEHOLDER: an unknown class (no vtable reference) with a NodeList at +0x04; Clear 009b8b20
// unlinks and deletes every node, last to first.
struct NodeListOwner {
    int unk_00;
    NodeList list;                              // +0x04

    void Clear();                               // 009b8b20 (placeholder name)
};

#endif
