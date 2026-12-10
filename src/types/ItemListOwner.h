#ifndef TYPES_ITEMLISTOWNER_H
#define TYPES_ITEMLISTOWNER_H
#include "VirtItem.h"
#include "Rec962040.h"

// PLACEHOLDER: an unknown class (no vtable reference) whose Clear 0098bf80 releases a list of
// polymorphic items {count +0xe0, data +0xe4} (block from the C-style heap) and an owned
// object at +0xb8.
struct ItemListOwner {
    int unk_00[46];
    Rec962040 *unk_b8;                          // +0xb8
    int unk_bc[9];
    int count;                                  // +0xe0
    VirtItem **items;                           // +0xe4

    void Clear();
};

#endif
