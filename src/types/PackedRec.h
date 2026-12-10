#ifndef TYPES_PACKEDREC_H
#define TYPES_PACKEDREC_H
#include "PackedRecPos.h"

struct Range;
extern Vec3 g_baseDir;                          // 01095f64

// A record read field by field from a stream by Load (009539e0). Placeholder name; the field
// meanings are unknown.
struct PackedRec {
    float unk_00;                               // +0x00 (read last; constructed as 0.0f)
    unsigned char unk_04;                       // +0x04 (read through a byte local)
    unsigned char unk_05;                       // +0x05
    unsigned char unk_06;                       // +0x06
    unsigned char unk_07;                       // +0x07
    short unk_08;                               // +0x08
    short unk_0a;                               // +0x0a
    PackedRecPos unk_0c;                        // +0x0c
    short unk_1c;                               // +0x1c
    // As built for each record PackedRecSet::Load (00954be0) reads; +0x05, +0x07 and +0x0a are
    // left alone.
    PackedRec()
    {
        unk_00 = 0.0f;
        unk_04 = 2;
        unk_06 = 4;
        unk_08 = -1;
        unk_0c.unk_00 = 0;
        unk_0c.unk_04 = g_baseDir;
        unk_1c = 0;
    }
    void Load(Range *r);                        // 009539e0 (placeholder name)
};

#endif
