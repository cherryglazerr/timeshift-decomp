#ifndef TYPES_TXMIMAGE_H
#define TYPES_TXMIMAGE_H

// Image data handed to a txmTEXTURE (vf12) and kept at txmTEXTURE +0x34.
struct txmIMAGE {
    int unk_00;                                 // +0x00
    int width;                                  // +0x04
    int height;                                 // +0x08
    int mips;                                   // +0x0c
    int format;                                 // +0x10

    void Release();                             // 00999700
    void Prepare();                             // 00999880
    txmIMAGE *Clone();                          // 0099c9a0
};

#endif
