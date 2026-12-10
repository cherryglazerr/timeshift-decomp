#ifndef TYPES_APITEM12_009480B0_H
#define TYPES_APITEM12_009480B0_H
#include "ApKey_009480b0.h"

// The 12-byte element of the ApArray instance whose Insert is 009480b0 (caller 009485b0, which
// keeps the array sorted by key->order; ApItem12Cmp_009480b0). Placeholder name.
struct ApItem12_009480b0 {
    ApKey_009480b0 *key;                        // +0x00
    int unk_04;                                 // +0x04
    int unk_08;                                 // +0x08
};

// Order of ApItem12_009480b0 by key->order; a null key sorts first. Placeholder name.
struct ApItem12Cmp_009480b0 {
    int operator()(const ApItem12_009480b0 &a, const ApItem12_009480b0 &b) const
    {
        ApKey_009480b0 *p = a.key;
        ApKey_009480b0 *q = b.key;
        if (p == 0 && q != 0)
            return -1;
        if (p != 0 && q == 0)
            return 1;
        if (p == 0 && q == 0)
            return 0;
        return p->order - q->order;
    }
};

#endif
