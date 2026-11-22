#ifndef TYPES_OWNERA_H
#define TYPES_OWNERA_H
#include "SlotStore.h"


// 00504b00
struct OwnerA {
    int unk_00[9];
    SlotStore *store;                           // +0x24
    void Shutdown();
};

#endif
