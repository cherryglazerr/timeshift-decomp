#ifndef TYPES_LINKUSER_H
#define TYPES_LINKUSER_H
#include "LinkOwner.h"


// 00404b20 (this in eax)
struct LinkUser {
    LinkOwner *owner;                           // +0x00
    LinkTarget *GetTarget() const;
};

#endif
