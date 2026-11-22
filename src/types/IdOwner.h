#ifndef TYPES_IDOWNER_H
#define TYPES_IDOWNER_H
#include "IdSlotArray.h"


// 00607960
struct IdOwner {
    int unk_00[89];
    IdSlotArray listA;                          // +0x164
    IdSlotArray listB;                          // +0x170
};

#endif
