#ifndef TYPES_HANDLEPAIR_H
#define TYPES_HANDLEPAIR_H
#include "RegHandle.h"


// 00501f90 (this in esi): two self-registering handles.
struct HandlePair {
    RegHandle a;                                // +0x00
    RegHandle b;                                // +0x04
    HandlePair();
};

#endif
