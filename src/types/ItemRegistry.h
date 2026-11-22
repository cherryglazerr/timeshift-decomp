#ifndef TYPES_ITEMREGISTRY_H
#define TYPES_ITEMREGISTRY_H
#include "IdSet.h"
#include "SetItem.h"


// 00949300
struct ItemRegistry {
    int unk_00[4];
    IdSet ids;                                  // +0x10
    void Unregister(SetItem *item);
};

#endif
