#ifndef TYPES_PLAYER_H
#define TYPES_PLAYER_H
#include "Body.h"
#include "../vpad.h"


// Polymorphic: slot 197 is called by Gen_00d79e18::vf76 (004791d0).
struct Player {
    VPAD100(a) VPAD10(b0) VPAD10(b1) VPAD10(b2) VPAD10(b3) VPAD10(b4) VPAD10(b5) VPAD10(b6) VPAD10(b7)
    VPAD10(b8) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4) VPAD1(c5) VPAD1(c6)  // slots 0-196
    virtual int vf197(int arg);                 // slot 197
    int unk_04[123];                            // +0x04
    int team;                                   // +0x1f0
    int unk_1f4[15];
    Body *body;                                 // +0x230
};

#endif
