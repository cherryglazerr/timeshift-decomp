#ifndef TYPES_CTRLBASE_H
#define TYPES_CTRLBASE_H
#include "../vpad.h"


struct CtrlBase {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4)
    virtual int GetState();                     // vtable +0x14
    VPAD1(b0) VPAD1(b1) VPAD1(b2)
    virtual void Input(int arg);                // vtable +0x24
};

#endif
