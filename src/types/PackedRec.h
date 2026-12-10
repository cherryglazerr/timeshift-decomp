#ifndef TYPES_PACKEDREC_H
#define TYPES_PACKEDREC_H
#include "PackedRecPos.h"

struct Range;

// A record read field by field from a stream by Load (009539e0). Placeholder name; the field
// meanings are unknown.
struct PackedRec {
    int unk_00;                                 // +0x00 (read last)
    unsigned char unk_04;                       // +0x04 (read through a byte local)
    unsigned char unk_05;                       // +0x05
    unsigned char unk_06;                       // +0x06
    unsigned char unk_07;                       // +0x07
    short unk_08;                               // +0x08
    short unk_0a;                               // +0x0a
    PackedRecPos unk_0c;                        // +0x0c
    short unk_1c;                               // +0x1c
    void Load(Range *r);                        // 009539e0 (placeholder name)
};

#endif
