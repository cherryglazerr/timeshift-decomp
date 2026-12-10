#ifndef TYPES_SLOTRESET18_H
#define TYPES_SLOTRESET18_H
#include "../ap_alloc.h"

// An 18-byte record of shorts and two bytes, all set to 0xff by Owner18::Reset (009a28e0; the
// shorts get 0x00ff, the value of the unsigned bytes in one chained assignment). Placeholder
// name.
struct Slot18 {
    short unk_00;                               // +0x00
    short unk_02;                               // +0x02
    short unk_04;                               // +0x04
    short unk_06;                               // +0x06
    short unk_08;                               // +0x08
    short unk_0a;                               // +0x0a
    unsigned char unk_0c;                       // +0x0c
    unsigned char unk_0d;                       // +0x0d
    short unk_0e;                               // +0x0e
    short unk_10;                               // +0x10
};

// A 12-byte record whose first member is a C-heap block (Owner18 +0x4c). Placeholder name.
struct Block12 {
    void *block;                                // +0x00
    int unk_04[2];                              // +0x04 unknown
};

// The object 009a28e0 resets: its Slot18 list (+0x28) back to -1, its Block12 list (+0x4c)
// freed, and six counts cleared. Placeholder name.
struct Owner18 {
    int unk_00[10];                             // +0x00 unknown
    Slot18 *slots;                              // +0x28
    int slotCount;                              // +0x2c
    int unk_30;                                 // +0x30 unknown
    int unk_34;                                 // +0x34
    int unk_38;                                 // +0x38 unknown
    int unk_3c;                                 // +0x3c
    int unk_40;                                 // +0x40 unknown
    int unk_44;                                 // +0x44
    int unk_48;                                 // +0x48
    Block12 *blocks;                            // +0x4c
    int blockCount;                             // +0x50
    void Reset();                               // 009a28e0 (placeholder name)
};

#endif
