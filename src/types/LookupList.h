#ifndef TYPES_LOOKUPLIST_H
#define TYPES_LOOKUPLIST_H
#include "LookupInfo.h"

// The entries of a LookupTable when it has its own list (+0xac; 00951560, 009515c0).
struct LookupList {
    LookupInfo **items;                         // +0x00
    int count;                                  // +0x04
};

#endif
