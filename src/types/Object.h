#ifndef TYPES_OBJECT_H
#define TYPES_OBJECT_H
#include "../vpad.h"
#include "AnimChannel.h"


// Shared virtual base of game objects: slot 5 returns a type code.
struct Object {
    VPAD1(a0) VPAD1(a1)
    virtual void SetActive(int on);             // +0x08
    VPAD1(a3) VPAD1(a4)
    virtual int GetType();                      // +0x14
    VPAD1(b6) VPAD1(b7) VPAD1(b8) VPAD1(b9) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4)
    virtual void Reset();                       // +0x3c
    VPAD1(d6) VPAD1(d7) VPAD1(d8)
    virtual AnimChannel *GetChannel(int i);     // +0x4c
};

#endif
