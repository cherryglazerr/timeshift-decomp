#ifndef TYPES_RIGOWNER_H
#define TYPES_RIGOWNER_H
#include "../vpad.h"


struct RigOwner {
    VPAD100(a) VPAD10(b0) VPAD10(b1) VPAD10(b2) VPAD10(b3) VPAD10(b4) VPAD10(b5) VPAD10(b6)
    VPAD10(b7) VPAD10(b8) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4)
    virtual void OnAnimsChanged();              // +0x30c
    int unk_04[230];
    unsigned int flags;                         // +0x39c
    int unk_3a0[2];
    int animA;                                  // +0x3a8
    int animB;                                  // +0x3ac
    int animC;                                  // +0x3b0
    int animSpeed;                              // +0x3b4
};

#endif
