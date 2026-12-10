#ifndef TYPES_STRNODELIST_H
#define TYPES_STRNODELIST_H
#include "StrNode.h"

// PLACEHOLDER: an unknown class (no vtable reference) with a circular list of StrNode at
// +0x14 (the node after head is the newest).
struct StrNodeList {
    int unk_00[5];
    StrNode *head;                              // +0x14

    StrNode *Add(const char *name);             // 009839d0 (placeholder name)
};

#endif
