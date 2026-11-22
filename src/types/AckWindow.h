#ifndef TYPES_ACKWINDOW_H
#define TYPES_ACKWINDOW_H

// 007a0a10
struct AckWindow {
    int unk_00[107];
    unsigned char unk_1ac;
    unsigned char lastBit;                      // +0x1ad
    unsigned char unk_1ae[2];
    int isNew;                                  // +0x1b0
    unsigned short lastSeq;                     // +0x1b4
    unsigned char unk_1b6[2];
    unsigned int bits[8];                       // +0x1b8
    void SetBit(int b) { bits[b >> 5] |= 1 << (b & 31); }
    void ClearBit(int b) { bits[b >> 5] &= ~(1 << (b & 31)); }
    void Receive(unsigned short seq, unsigned char bit);
};

#endif
