#ifndef TYPES_INVENTORY_H
#define TYPES_INVENTORY_H
#include "Item.h"


// 00566ae0
struct Inventory {
    int unk_00[4];
    Item *items[16];                            // +0x10
    int count;                                  // +0x50
    int TryAdd(Item *it);
    void Insert(Item *it);                      // 00566880 (this in edi, it in eax)
};

#endif
