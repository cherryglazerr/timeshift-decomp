#ifndef TYPES_REFCOUNTED_H
#define TYPES_REFCOUNTED_H
#include "WinTypes.h"
#include "../win32_api.h"


// Intrusive reference count (0047c430 / 00417240). It is a non-primary base, so
// every conversion to it carries a null check.
struct RefCounted {
    LONG refs;
    static RefCounted *Ref(RefCounted *rc)
    {
        if (rc)
            InterlockedIncrement(&rc->refs);
        return rc;
    }
    // true when the last reference went away
    static int Unref(RefCounted *rc)
    {
        if (rc == 0)
            return 0;
        InterlockedDecrement(&rc->refs);
        return rc->refs <= 0;
    }
};

#endif
