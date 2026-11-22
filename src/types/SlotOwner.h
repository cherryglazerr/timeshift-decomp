#ifndef TYPES_SLOTOWNER_H
#define TYPES_SLOTOWNER_H
#include "Slot12.h"
#include "Triple.h"


// 0075e410
struct SlotOwner {
    int head;                                   // +0x00
    int unk_04[5];
    int tail;                                   // +0x18
    int unk_1c[14];
    Slot12 slots[3];                            // +0x54
    Triple extra;                               // +0x78
    SlotOwner();
};

#endif
