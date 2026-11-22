#ifndef TYPES_METER_H
#define TYPES_METER_H
#include "../vpad.h"
#include "Gauge.h"


extern unsigned int g_gameFlags;                // 00fcace8

// 00585a20 (this in esi)
struct Meter {
    VPAD10(a) VPAD10(b) VPAD10(c) VPAD1(d0) VPAD1(d1) VPAD1(d2)
    virtual float GetLevel();                   // vtable +0x84
    int unk_04[41];
    Gauge gauge;                                // +0xa8
    void Update();
};

#endif
