#ifndef TYPES_VALUESINK_H
#define TYPES_VALUESINK_H
#include "ValueSrc.h"


// 009335f0
struct ValueSink {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void OnValue(int v);                // vtable +0x18
    int value;                                  // +0x04
    int unk_08[4];
    int suppress;                               // +0x18
    unsigned f0 : 1, f1 : 1, f2 : 1, f3 : 1, locked : 1;   // +0x1c
    bool IsLocked() const { return locked; }
    void SetFrom(const ValueSrc *src);
};

#endif
