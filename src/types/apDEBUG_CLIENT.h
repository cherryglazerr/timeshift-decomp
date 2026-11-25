#ifndef TYPES_APDEBUG_CLIENT_H
#define TYPES_APDEBUG_CLIENT_H
#include "apDEBUG_MSG_QUEUE.h"

// apDEBUG_CLIENT (RTTI .?AVapDEBUG_CLIENT@@, base apDEBUG_MSG_QUEUE at +0x08: a virtual
// base, the primary vtable 00dbc7b0 holds only the client's own slots and the base's
// table is 00dbc7e0). Slot names unknown.
class apDEBUG_CLIENT : public virtual apDEBUG_MSG_QUEUE {
public:
    virtual int vf00(int a);                    // 007ec7a0
    virtual void vf01();                        // 007ec7b0
    virtual int vf02();                         // 007ec7c0
    virtual void vf03();                        // 007ec7d0
    virtual void vf04();                        // 007ec7e0
    virtual void vf05(int a);                   // 007ec7f0
    virtual int vf06(int a, int b, int c, int d);   // 007ec800
    virtual int vf07(int a, int b);             // 007ec810
    virtual int vf08(int a, int b);             // 007ec820
    virtual int vf09(int a, int b, int c);      // 007ec830
    virtual void vf10(int a);                   // 007ec840
};

#endif
