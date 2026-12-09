#ifndef TYPES_PACKITEM_H
#define TYPES_PACKITEM_H

// A 32-byte element of PackSet (00914170); only the int at +0x10 is saved.
struct PackItem {
    int unk_00[4];                              // +0x00
    int unk_10;                                 // +0x10
    int unk_14[3];                              // +0x14
};

#endif
