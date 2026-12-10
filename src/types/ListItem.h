#ifndef TYPES_LISTITEM_H
#define TYPES_LISTITEM_H
#include "../ap_alloc.h"

// PLACEHOLDER: the record NodeListOwner::Add (009b8cb0) may build a node from; only the short at
// +0x02 is read there.
struct ListItemSrc {
    short unk_00;                               // +0x00
    short unk_02;                               // +0x02
};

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
    // As built by NodeListOwner::Add (009b8cb0).
    ListItem() : unk_00(0), unk_04(0), unk_08(-1), unk_0c(0), unk_10(0), unk_14(0.0f), unk_18(0) {}
    // Fill from a source record (009b7ef0, out of line; the third argument is src's +0x02).
    void Init(int a, int b, int s, const ListItemSrc *src, int d, float e, int f);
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
