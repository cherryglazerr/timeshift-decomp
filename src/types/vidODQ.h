#ifndef TYPES_VIDODQ_H
#define TYPES_VIDODQ_H
#include "StampArg.h"

// vidODQ (RTTI .?AVvidODQ@@, no base classes), vtable 00db7de8: base of the vidODQ_*
// vertex data queries. Slot 0 sets the query up from a StampArg, slot 1 returns the
// data. Every derived class has an implicit destructor (their deleting destructors
// store this vtable). Stamped (batch1) is a vidODQ_GRASS_* query.
// Packed to 4: the game has the int at +0x04 and the __int64 at +0x08 behind the vptr;
// with default packing MSVC pads the vptr to 8 and every member moves by 8 (batch14).
#pragma pack(push, 4)
class vidODQ {
public:
    virtual void vf00(StampArg *a);             // 007a1480
    virtual void *vf01(StampArg *a, int b);     // 007a1490
    virtual ~vidODQ() {}                        // slot 2: 007a14b0 (deleting)

    int unk_04;                                 // +0x04
    unsigned __int64 flags;                     // +0x08
    union {
        int unk_10;                             // +0x10
        float texScale;                         // +0x10 (vidODQ_TEX 007ad050)
    };
    int unk_14;                                 // +0x14
    union {
        int unk_18;                             // +0x18
        int time;                               // +0x18 (GRASS queries: g_game->time)
    };
    int value;                                  // +0x1c
};
#pragma pack(pop)

#endif
