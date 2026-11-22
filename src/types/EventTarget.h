#ifndef TYPES_EVENTTARGET_H
#define TYPES_EVENTTARGET_H

struct EventTarget {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Handle(int src, int ctx, int arg);   // vtable +0x10
};

#endif
