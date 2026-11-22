#ifndef TYPES_LISTENER_H
#define TYPES_LISTENER_H
#include "ListenerBase.h"
#include "SharedRef.h"
#include "UserCounter.h"


// 005094e0 (this in esi)
struct Listener : ListenerBase {
    SharedRef name;                             // +0x48
    int unk_4c[4];
    UserCounter *counter;                       // +0x5c
    void Detach();
};

#endif
