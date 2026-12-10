#ifndef TYPES_LISTITEM_H
#define TYPES_LISTITEM_H
#include "../ap_alloc.h"

// The payload part of a ListNode. Its destructor (inlined in NodeListOwner::Clear 009b8b20)
// frees the block at +0x10 and resets the other fields.
struct ListItem {
    int unk_00;                                 // +0x00
    int unk_04;                                 // +0x04
    int unk_08;                                 // +0x08 (-1 when reset)
    int unk_0c;
    void *unk_10;                               // +0x10 (C-style heap block)
    float unk_14;                               // +0x14
    int unk_18;                                 // +0x18
    ~ListItem()
    {
        if (unk_10) {
            apFree(unk_10);
            unk_10 = 0;
        }
        unk_00 = 0;
        unk_04 = 0;
        unk_08 = -1;
        unk_14 = 0.0f;
        unk_18 = 0;
    }
};

#endif
