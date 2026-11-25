#ifndef TYPES_SHAREDREF_H
#define TYPES_SHAREDREF_H
#include <string.h>
#include "RegHandle.h"


// Counted reference to a SharedRep; the block is freed with the last reference.
// Derived from RegHandle, which holds the pointer and the empty-string init (00402a90).
struct SharedRef : RegHandle {
    SharedRef()
    {
        rep = 0;
        Register();
    }
    SharedRef(const SharedRef &o)
    {
        rep = o.rep;
        rep->refs++;
    }
    // From a C string: the empty string is shared, others get their own block.
    SharedRef(const char *s)
    {
        if (s == 0 || *s == 0) {
            SharedRef empty;
            rep = empty.rep;
            rep->refs++;
        } else {
            int len = 0;
            while (s[len] != 0) {
                if (++len >= 0x7fffffff)
                    break;
            }
            int size = len + 16;
            SharedRep *r = (SharedRep *)operator new(size != 0 ? size : 1);
            r->refs = 1;
            r->length = len;
            r->capacity = len;
            r->text[len] = 0;
            rep = r;
            memcpy(r->text, s, len);
        }
    }
    ~SharedRef()
    {
        SharedRep *r = rep;                     // loaded once (txmTEXTURE::~txmTEXTURE)
        if (--r->refs == 0)
            delete r;
    }
    const char *CStr() const { return rep->text; }
    void Release()
    {
        SharedRep *r = rep;                     // loaded once (operator=: 00415b20, 006c69b0)
        if (--r->refs == 0)
            delete r;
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
