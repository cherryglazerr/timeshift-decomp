#ifndef TYPES_RESHOLDER_H
#define TYPES_RESHOLDER_H
#include "BoundsOwner.h"
#include "PSlot.h"
#include "ResItem.h"

// L's mesh (L::p, +0x28). Placeholder name. Merged from P (housekeeping 2026-12-11).
struct ResHolder {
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
    BoundsOwner *q;                             // +0x98
    float unk_9c;                               // +0x9c
    float unk_a0;                               // +0xa0
    ResItem **handle;                           // +0xa4: the items, a heap block (resized by
                                                // L::ResizeA4 00984920, freed with apFree by
                                                // L::ReleaseHandle 009849a0)
    short count;                                // +0xa8 (items in use; 00987600)
    short unk_aa;                               // +0xaa
    int unk_ac;                                 // +0xac
    short unk_b0;                               // +0xb0 (-1 after Init)
    unsigned char unk_b2;                       // +0xb2 (0xff after Init)
    unsigned char unk_b3;                       // +0xb3
    unsigned char unk_b4;                       // +0xb4
    unsigned char unk_b5;                       // +0xb5
    unsigned char unk_b6;                       // +0xb6 (0x80 after Init)
    void Reset() { slots[0].Reset(); }
    ResHolder();                                // 00984a30
};

#endif
