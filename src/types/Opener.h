#ifndef TYPES_OPENER_H
#define TYPES_OPENER_H
#include "../vpad.h"


// 00765f30 (this in esi, arguments in edx / ecx)
struct Opener {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4) VPAD1(a5) VPAD1(a6) VPAD1(a7)
    virtual int Open(int a, int b);             // vtable +0x20
    int unk_04[7];
    unsigned int flags;                         // +0x20
    int TryOpen(int a, int b);
};

#endif
