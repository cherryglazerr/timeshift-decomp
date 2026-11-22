#ifndef TYPES_STATEPAIR_H
#define TYPES_STATEPAIR_H
#include "StateBase.h"


// 00577ba0 (this in ecx, o in edx)
struct StatePair : StateBase {
    int a;                                      // +0x244
    int b;                                      // +0x248
    void Assign(const StatePair &o);
};

#endif
