#ifndef TYPES_APSTRHANDLE_H
#define TYPES_APSTRHANDLE_H
#include "RegHandle.h"
#include "../ap_alloc.h"

// A refcounted string handle with apSTRING's copy and assignment (blocks freed with apFree) but
// no destructor: Rec1cSorter::Swap (00972eb0) releases its temporary explicitly and has no
// unwind code. Placeholder name; probably the same string as apSTRING in another declaration.
struct ApStrHandle : RegHandle {
    ApStrHandle(const ApStrHandle &o)
    {
        rep = o.rep;
        rep->refs++;
    }
    void Release()
    {
        SharedRep *r = rep;
        if (--r->refs == 0)
            apFree(r);
    }
    ApStrHandle &operator=(const ApStrHandle &o)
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
