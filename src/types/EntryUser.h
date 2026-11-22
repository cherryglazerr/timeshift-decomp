#ifndef TYPES_ENTRYUSER_H
#define TYPES_ENTRYUSER_H
#include "EntrySet.h"


// 00589fa0
struct EntryUser {
    int unk_00[30];
    EntrySet *set;                              // +0x78
    int unk_7c[11];
    int current;                                // +0xa8
    int PickBest();
};

#endif
