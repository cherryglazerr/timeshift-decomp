#ifndef TYPES_IDSLOTARRAY_H
#define TYPES_IDSLOTARRAY_H
#include "IdSlot.h"


struct IdSlotArray {
    IdSlot *data;                               // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
};

#endif
