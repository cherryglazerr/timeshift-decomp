#ifndef TYPES_TEXSLOTSET_H
#define TYPES_TEXSLOTSET_H
#include "txmTEXTURE.h"

// PLACEHOLDER: an unknown record with a kind byte and texture slots; MarkTextures (0093cea0)
// sets bit 11 of every texture it uses: the two at +0x08 / +0x0c, then by kind all seven slots
// from +0x18 (kind 0), slots 1-2 (kind 1) or slot 0 (kind 4). The kind byte and the two
// textures sit where vidLAYER has them; whether it is a vidLAYER is not known.
struct TexSlotSet {
    signed char kind;                           // +0x00
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char unk_03;
    int unk_04;                                 // +0x04
    txmTEXTURE *texA;                           // +0x08
    txmTEXTURE *texB;                           // +0x0c
    int unk_10;
    int unk_14;
    txmTEXTURE *slots[7];                       // +0x18

    void MarkTextures();                        // 0093cea0 (placeholder name)
};

#endif
