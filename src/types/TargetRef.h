#ifndef TYPES_TARGETREF_H
#define TYPES_TARGETREF_H
#include "LinkTarget.h"


// Pointer to a slot that holds the target (null slot = no target).
struct TargetRef {
    LinkTarget **slot;
    LinkTarget *Get() const
    {
        if (slot)
            return *slot;
        return 0;
    }
};

#endif
