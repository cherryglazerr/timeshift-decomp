#ifndef TYPES_SAVEREC_H
#define TYPES_SAVEREC_H
#include "Vec3.h"

struct Range;

// 00953930: a small record written field by field to a Range (name unknown; no vtable).
struct SaveRec {
    float unk_00;                               // +0x00
    unsigned char unk_04;                       // +0x04
    unsigned char unk_05;                       // +0x05
    unsigned char unk_06;                       // +0x06
    unsigned char unk_07;                       // +0x07
    unsigned short unk_08;                      // +0x08
    unsigned short unk_0a;                      // +0x0a
    int unk_0c;                                 // +0x0c
    Vec3 unk_10;                                // +0x10
    unsigned short unk_1c;                      // +0x1c
    void Save(Range *r);                        // 00953930 (name guessed)
};

#endif
