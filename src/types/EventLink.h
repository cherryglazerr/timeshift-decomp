#ifndef TYPES_EVENTLINK_H
#define TYPES_EVENTLINK_H
#include "EventTarget.h"


// 0093ee30
struct EventLink {
    int unk_00;
    EventTarget *target;                        // +0x04
    int source;                                 // +0x08
    int unk_0c;
    int pending;                                // +0x10
    void Fire(int arg);
};

#endif
