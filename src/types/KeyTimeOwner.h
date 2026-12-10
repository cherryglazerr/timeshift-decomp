#ifndef TYPES_KEYTIMEOWNER_H
#define TYPES_KEYTIMEOWNER_H
#include "KeyTimeArray.h"

// The object holding a KeyTimeArray at +0xa4 (Lookup 00963ec0). Placeholder name.
struct KeyTimeOwner {
    int unk_00[41];                             // +0x00 unknown
    KeyTimeArray keys;                          // +0xa4
    KeyTime *Lookup(unsigned int id, float time);   // 00963ec0 (placeholder name)
};

#endif
