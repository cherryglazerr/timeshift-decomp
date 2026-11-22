#ifndef TYPES_LINKABLE_H
#define TYPES_LINKABLE_H
#include "Object.h"


// A type-10 object (a weapon) is reached through this link interface at +0x308.
struct Linkable : virtual Object {
    virtual void LinkV0();
};

#endif
