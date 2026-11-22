#ifndef TYPES_CHILD_H
#define TYPES_CHILD_H
#include "MsgTarget.h"


// 004274c0
struct Child {
    virtual void Direct();                      // vtable +0x00
    MsgTarget *owner;                           // +0x04
    void Notify(int arg);
};

#endif
