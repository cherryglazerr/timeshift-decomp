#ifndef TYPES_NETSTATUS_H
#define TYPES_NETSTATUS_H
#include "../vpad.h"


// The object at g_netStatus (01096160).
struct NetStatus {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual int HasError();                     // +0x0c
    virtual const char *GetErrorText();         // +0x10
};

#endif
