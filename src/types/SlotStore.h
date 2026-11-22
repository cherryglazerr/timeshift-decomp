#ifndef TYPES_SLOTSTORE_H
#define TYPES_SLOTSTORE_H
#include "SlotItem.h"


// 00665c80
struct SlotStore {
    int unk_00[1341];
    SlotItem *items[13];                        // +0x14f4
    void DeleteAll();
};

#endif
