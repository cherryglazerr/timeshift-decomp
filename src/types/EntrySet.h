#ifndef TYPES_ENTRYSET_H
#define TYPES_ENTRYSET_H
#include "EntryArray.h"


struct EntrySet {
    int unk_00[27];
    EntryArray entries;                         // +0x6c
    int unk_74;
    Named *key;                                 // +0x78
};

#endif
