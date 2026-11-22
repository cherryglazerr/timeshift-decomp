#ifndef TYPES_OWNERB_H
#define TYPES_OWNERB_H
#include "SlotStore.h"


// 0067ec90
struct OwnerB {
    int unk_00[9];
    SlotStore *store;                           // +0x24
    void Shutdown();
};

#endif
