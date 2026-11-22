#ifndef TYPES_MESSENGER_H
#define TYPES_MESSENGER_H
#include "../vpad.h"
#include "MsgTarget.h"


// The object at g_messenger (00fcab38).
struct Messenger {
    VPAD10(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4)
    virtual void Send(MsgTarget *to, int id, void *msg, int arg);   // vtable +0x3c
};

#endif
