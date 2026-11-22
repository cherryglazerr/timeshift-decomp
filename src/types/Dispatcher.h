#ifndef TYPES_DISPATCHER_H
#define TYPES_DISPATCHER_H
#include "../vpad.h"


// 007ad3e0 (this in ecx, the last argument in edx)
struct Dispatcher {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual int Handle(int a0, int name, int a2, int a3, int a4);   // vtable +0x0c
    int *names;                                 // +0x04
    int Dispatch(int a0, char kind, int a2, int a3, int a4);
};

#endif
