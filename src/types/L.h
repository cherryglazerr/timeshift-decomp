#ifndef TYPES_L_H
#define TYPES_L_H
#include "P.h"
#include "LFlags.h"
#include "Vec3.h"


// 00463880
struct L {
    unsigned int unk_00;                        // +0x00 (bits 2-5 cleared by 009730f0)
    int unk_04[2];                              // +0x04
    LFlags flags;                               // +0x0c
    int unk_10;
    int unk_14;                                 // +0x14 (cleared by ReleaseData; vertex count for
                                                // 00989e90)
    int unk_18[4];
    P *p;                                       // +0x28
    L *next;                                    // +0x2c (circular list of siblings)
    int unk_30[2];
    L *children;                                // +0x38 (first child)
    void Touch();
    void SetCell(int row, int col, int value);
    void ReleaseData();                         // 00984f40 (placeholder name)
    void ReleaseBufSet();                       // 009730f0 (placeholder name)
    void ReleaseBuf(unsigned int i);            // 00985310 (placeholder name)
    void ReleaseRow4();                         // 009858f0 (placeholder name)
    void GetPoint(int i, Vec3 *out, int a);     // 0094c260 (placeholder name)
    void GetNormal(int i, Vec3 *out);           // 0094c2b0 (placeholder name)
    bool IsBit1() const { return (flags.bits >> 1) & 1; }
    bool IsBit4() const { return (flags.bits >> 4) & 1; }
    bool IsBit6() const { return (flags.bits >> 6) & 1; }
    bool IsBit28() const { return (flags.bits >> 28) & 1; }
};

#endif
