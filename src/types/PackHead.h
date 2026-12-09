#ifndef TYPES_PACKHEAD_H
#define TYPES_PACKHEAD_H

// The object PackSet points to first (00914170): four floats from +0x10 are saved.
struct PackHead {
    int unk_00[4];                              // +0x00
    float unk_10;                               // +0x10
    float unk_14;                               // +0x14
    float unk_18;                               // +0x18
    float unk_1c;                               // +0x1c
};

#endif
