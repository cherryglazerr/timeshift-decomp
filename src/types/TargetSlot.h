#ifndef TYPES_TARGETSLOT_H
#define TYPES_TARGETSLOT_H
#include "TargetRef.h"


// 8-byte entry of ItemTable (00519160).
struct TargetSlot {
    int key;                                    // +0x00
    TargetRef ref;                              // +0x04
};

#endif
