#ifndef TYPES_STAMPED_H
#define TYPES_STAMPED_H
#include "StampArg.h"


// 007c8c00 / 007c8e20 / 007c9030 / 007c9220
struct Stamped {
    int unk_00;
    int unk_04;
    unsigned __int64 flags;                     // +0x08
    int unk_10;
    int unk_14;
    int time;                                   // +0x18
    int value;                                  // +0x1c
    void Set01000000(StampArg *a);
    void Clear80000000(StampArg *a);
    void Set02000000(StampArg *a);
    void Set04000000(StampArg *a);
};

#endif
