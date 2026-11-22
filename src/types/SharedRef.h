#ifndef TYPES_SHAREDREF_H
#define TYPES_SHAREDREF_H
#include "SharedRep.h"


// Counted reference to a SharedRep; the block is freed with the last reference.
struct SharedRef {
    SharedRep *rep;
    void Release()
    {
        if (--rep->refs == 0)
            delete rep;
    }
    SharedRef &operator=(const SharedRef &o)
    {
        if (&o != this) {
            Release();
            rep = o.rep;
            rep->refs++;
        }
        return *this;
    }
};

#endif
