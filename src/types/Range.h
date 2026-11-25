#ifndef TYPES_RANGE_H
#define TYPES_RANGE_H
#include "../vpad.h"
#include "RangeEntry.h"

// 00935760, 009350e0. A polymorphic writer-like object; slot names unknown.
struct Range {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3)
    virtual void vf04(int a);                   // slot 4 (+0x10)
    VPAD1(a5)
    virtual void vf06(int pos);                 // slot 6 (+0x18): seek
    int start;                                  // +0x04
    int end;                                    // +0x08
    int count;                                  // +0x0c: entries
    int unk_10;                                 // +0x10
    RangeEntry *entries;                        // +0x14
    int unk_18;                                 // +0x18
    union {
        unsigned flags;                         // +0x1c (Clear zeroes the whole word)
        struct {
            unsigned f0 : 1, keep : 1, bit2 : 1, bit3 : 1, bit4 : 1, bit5 : 1, bit6 : 1;
        };
    };
    bool IsKeep() const { return keep; }
    bool IsBit3() const { return bit3; }
    bool IsBit4() const { return bit4; }
    bool IsBit6() const { return bit6; }
    bool Clear();                               // 009350e0
    void Reset();                               // 00935760
    void Write(const void *p, int size, int align);   // 00934c80
    int WriteString(const char *s);             // 00933f60 (name guessed)
    void WriteInt(int v) { Write(&v, sizeof(v), 4); }   // apLOG_CON_CB 007e71b0
};

#endif
