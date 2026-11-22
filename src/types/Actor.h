#ifndef TYPES_ACTOR_H
#define TYPES_ACTOR_H
#include "../vpad.h"
#include "Ctrl.h"
#include "Child.h"


// 004215f0
struct Actor {
    VPAD100(a) VPAD10(b0) VPAD10(b1) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4)
    VPAD1(c5) VPAD1(c6) VPAD1(c7)
    virtual int CanInput();                     // vtable +0x200
    VPAD10(d0) VPAD1(e0) VPAD1(e1) VPAD1(e2) VPAD1(e3) VPAD1(e4) VPAD1(e5) VPAD1(e6)
    virtual Ctrl *GetCtrl();                    // vtable +0x248
    int unk_04[183];
    Child child;                                // +0x2e0
    int unk_2e8[2];
    int triggered;                              // +0x2f0
    void OnInput(int arg);
};

#endif
