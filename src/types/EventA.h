#ifndef TYPES_EVENTA_H
#define TYPES_EVENTA_H
#include "GameEvent.h"


// 004f3960 (this in eax), vftable 00d8c0cc
struct EventA : GameEvent {
    EventA(Body *t);
    virtual void Dispatch();
};

#endif
