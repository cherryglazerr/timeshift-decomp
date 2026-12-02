#ifndef TYPES_NETSESSION_H
#define TYPES_NETSESSION_H
#include "../vpad.h"
#include "NetAddr.h"

// The network session object at 01096148 (placeholder name; class and vtable unknown). The
// GameSpy drivers report peers to it and send small messages through it. Only the slots
// used so far.
struct NetSession {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4)
    virtual void vf05(const void *to, int count, const void *data, int size);   // slot 5 (send a message)
    virtual void vf06(const NetAddr *to, const void *data, int size);   // slot 6 (send to an address)
    VPAD1(a7) VPAD1(a8) VPAD1(a9)
    virtual void vf10(int peer, const char *reason);                // slot 10 (drop a peer with a UI error key)
    VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4) VPAD1(b5) VPAD1(b6) VPAD1(b7)
    virtual void vf18(int peer, const void *data, int size, int a3, int a4);   // slot 18 (send)
};

#endif
