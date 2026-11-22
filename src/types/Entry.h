#ifndef TYPES_ENTRY_H
#define TYPES_ENTRY_H
#include "Named.h"


struct Entry {
    int unk_00;
    Named *named;                               // +0x04
    int unk_08[2];
    int order;                                  // +0x10
    int priority;                               // +0x14
    unsigned int flags;                         // +0x18, bit 0: enabled
};

#endif
