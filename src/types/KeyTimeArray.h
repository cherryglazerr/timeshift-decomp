#ifndef TYPES_KEYTIMEARRAY_H
#define TYPES_KEYTIMEARRAY_H
#include "KeyTime.h"
#include "KeyTimeCompare.h"

// A sorted array of KeyTime pointers (009630c0 binary-searches it). Placeholder name.
struct KeyTimeArray {
    KeyTime **data;                             // +0x00
    int count;                                  // +0x04
    // Index of the entry equal to key under cmp, or -1.
    int Find(KeyTime *const &key, KeyTimeCompare cmp);  // 009630c0 (placeholder name)
};

#endif
