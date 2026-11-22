#ifndef TYPES_RATETABLE_H
#define TYPES_RATETABLE_H
#include "RateControl.h"


// 0077e890 (index in eax, this in ecx)
struct RateTable {
    int unk_00[3];
    RateControl slots[16];                      // +0x0c
    void Update(int i);
};

#endif
