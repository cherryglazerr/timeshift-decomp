#ifndef TYPES_NETCONN_H
#define TYPES_NETCONN_H
#include "../vpad.h"


struct NetConn {
    VPAD10(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4)
    virtual int HasFailed();                    // +0x3c
    virtual const char *GetFailText();          // +0x40
    VPAD10(c) VPAD10(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)
    virtual int IsClosed();                     // +0xa0
    virtual const char *GetCloseText();         // +0xa4
};

#endif
