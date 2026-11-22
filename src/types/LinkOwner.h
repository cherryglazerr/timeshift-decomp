#ifndef TYPES_LINKOWNER_H
#define TYPES_LINKOWNER_H
#include "WeakLink.h"


struct LinkOwner {
    int unk_00[7];
    WeakLink link;                              // +0x1c
};

#endif
