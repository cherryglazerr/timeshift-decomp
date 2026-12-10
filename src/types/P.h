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
    union {
        int unk_90;                             // +0x90 (-1 after Init: one dword store)
        struct {
            unsigned char unk_90b[3];           // +0x90
            unsigned char level;                // +0x93 (scales the lighting of 00989e90)
        };
    };
    int unk_94;                                 // +0x94
    Q *q;                                       // +0x98
    float unk_9c;                               // +0x9c
    float unk_a0;                               // +0xa0
    int *unk_a4;                                // +0xa4 (L::ResizeA4 00984920)
    short unk_a8;                               // +0xa8: entries in unk_a4
    short unk_aa;                               // +0xaa
    int unk_ac;                                 // +0xac
    short unk_b0;                               // +0xb0 (-1 after Init)
    unsigned char unk_b2;                       // +0xb2 (0xff after Init)
    unsigned char unk_b3;                       // +0xb3
    unsigned char unk_b4;                       // +0xb4
    unsigned char unk_b5;                       // +0xb5
    unsigned char unk_b6;                       // +0xb6 (0x80 after Init)
    void Reset() { slots[0].Reset(); }
    P();                                        // 00984a30
};

#endif
