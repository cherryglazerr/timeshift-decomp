#ifndef TYPES_LOOKUPUSER_H
#define TYPES_LOOKUPUSER_H
#include "LookupTable.h"


// 0096f740
struct LookupUser {
    int unk_00;
    LookupTable *table;                         // +0x04
    int enabled;                                // +0x08
    int unk_0c[4];
    int key;                                    // +0x1c
    int IsActive();
};

#endif
