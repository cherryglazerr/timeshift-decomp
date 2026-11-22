#ifndef TYPES_ITEMTABLE_H
#define TYPES_ITEMTABLE_H
#include "TargetSlot.h"


// 00519160 (index in eax)
struct ItemTable {
    int unk_00[183];
    TargetSlot *items;                          // +0x2dc
    int count;                                  // +0x2e0
    LinkTarget *Get(int i) const;
};

#endif
