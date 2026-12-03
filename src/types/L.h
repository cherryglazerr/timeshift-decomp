#ifndef TYPES_L_H
#define TYPES_L_H
#include "P.h"


// 00463880
struct L {
    int unk_00[3];
    unsigned int flags;                         // +0x0c (bit 1: data not owned; bit 28: has data)
    int unk_10;
    int unk_14;                                 // +0x14 (cleared by ReleaseData)
    int unk_18[4];
    P *p;                                       // +0x28
    L *next;                                    // +0x2c (circular list of siblings)
    int unk_30[2];
    L *children;                                // +0x38 (first child)
    void Touch();
    void SetCell(int row, int col, int value);
    void ReleaseData();                         // 00984f40 (placeholder name)
    bool IsBit1() const { return (flags >> 1) & 1; }
    bool IsBit28() const { return (flags >> 28) & 1; }
};

#endif
