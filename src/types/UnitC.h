#ifndef TYPES_UNITC_H
#define TYPES_UNITC_H
#include "ResOwner.h"
#include "Sub320.h"


// 004c1530
struct UnitC : ResOwner {
    int unk_234[59];
    Sub320 sub;                                 // +0x320
    void Shutdown();
};

#endif
