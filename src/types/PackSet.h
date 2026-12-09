#ifndef TYPES_PACKSET_H
#define TYPES_PACKSET_H
#include "PackHead.h"
#include "PackItem.h"

// Written to a Range by the free function 00914170 (class and meaning unknown).
struct PackSet {
    PackHead *head;                             // +0x00
    PackItem *items;                            // +0x04
    int count;                                  // +0x08
    int unk_0c[5];                              // +0x0c
    unsigned char *bytes;                       // +0x20
    int byteCount;                              // +0x24
    int Total() const
    {
        int sum = 0;
        for (int i = 0; i < count; i++)
            sum += items[i].unk_10;
        return sum;
    }
};

#endif
