#ifndef TYPES_P_H
#define TYPES_P_H
#include "Q.h"
#include "PSlot.h"


struct P {
    PSlot slots[17];                            // +0x00 (one per released buffer: L::ReleaseData
                                                // slot 0, 009858f0 slot 1, 00985570 slots 2-4,
                                                // 00985310 slots 5-9, 00985b80 slots 10-, 009730f0
                                                // slots 15 and 16)
    int unk_88[2];                              // +0x88 unknown
    unsigned char unk_90;                       // +0x90
    unsigned char unk_91;                       // +0x91
    unsigned char unk_92;                       // +0x92
    unsigned char level;                        // +0x93 (scales the lighting of 00989e90)
    int unk_94;                                 // +0x94
    Q *q;                                       // +0x98
    int unk_9c[2];                              // +0x9c
    int *unk_a4;                                // +0xa4 (L::ResizeA4 00984920)
    short unk_a8;                               // +0xa8: entries in unk_a4
    void Reset() { slots[0].Reset(); }
};

#endif
