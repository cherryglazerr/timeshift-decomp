#ifndef TYPES_QBUFSET_H
#define TYPES_QBUFSET_H

// Five buffers reached from BoundsOwner (was Q; +0x44), freed with apFree and then deleted by 009730f0.
// 0x48 bytes (L::UnshareBufSet 00974060 allocates a copy). Name unknown.
struct QBufSet {
    int unk_00;                                 // +0x00
    void *buf04;                                // +0x04
    int unk_08[2];                              // +0x08
    short *buf10;                               // +0x10 (node indices, 00970d00)
    int count10;                                // +0x14 (entries of buf10)
    int unk_18;                                 // +0x18
    void *buf1c;                                // +0x1c
    int unk_20[3];                              // +0x20
    void *buf2c;                                // +0x2c
    int unk_30[3];                              // +0x30
    void *buf3c;                                // +0x3c
    int unk_40;                                 // +0x40
    int unk_44;                                 // +0x44
    QBufSet(const QBufSet &o);                  // 009618a0 (out of line; copies the buffers)
};

#endif
