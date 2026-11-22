#ifndef TYPES_EVENTB_H
#define TYPES_EVENTB_H
#include "GameEvent.h"
#include "Player.h"


// 0054c5d0 (this in eax, player in ecx), vftable 00d96130
struct EventB : GameEvent {
    EventB(const Player *p);
    virtual void Dispatch();
};

#endif
