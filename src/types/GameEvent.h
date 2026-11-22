#ifndef TYPES_GAMEEVENT_H
#define TYPES_GAMEEVENT_H
#include "Body.h"


// Event base: five cleared words, a target and flags (004f3960, 0054c5d0).
struct GameEvent {
    virtual void Dispatch();
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    Body *target;                               // +0x18
    unsigned int flags;                         // +0x1c
    GameEvent(Body *t, unsigned int f)
        : unk_04(0), unk_08(0), unk_0c(0), unk_10(0), unk_14(0), target(t), flags(f) {}
};

#endif
