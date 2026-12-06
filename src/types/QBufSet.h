#ifndef TYPES_QBUFSET_H
#define TYPES_QBUFSET_H

// Five buffers reached from Q (+0x44), freed with apFree and then deleted by 009730f0.
// Name and size unknown.
struct QBufSet {
    int unk_00;                                 // +0x00
    void *buf04;                                // +0x04
    int unk_08[2];                              // +0x08
    void *buf10;                                // +0x10
    int unk_14[2];                              // +0x14
    void *buf1c;                                // +0x1c
    int unk_20[3];                              // +0x20
    void *buf2c;                                // +0x2c
    int unk_30[3];                              // +0x30
    void *buf3c;                                // +0x3c
};

#endif
