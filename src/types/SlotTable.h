#ifndef TYPES_SLOTTABLE_H
#define TYPES_SLOTTABLE_H
#include "Slot.h"
#include "Record.h"


// 00768390
struct SlotTable {
    Slot slots[32];                             // +0x000
    int unk_b80[6];
    Record records[1];                          // +0xb98
    int GetSlotValue(int i);
};

#endif
