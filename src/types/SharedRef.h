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
    // A writable block of at least n characters, unshared first (0063ecf0, placeholder name).
    char *GetBuffer(int n);
    // Length = position of the first 0 within the capacity; with none, the capacity (and the
    // text is terminated there). Inline (Range::ReadSharedString 00934ba0; placeholder name).
    void FixLength()
    {
        for (int i = 0; i <= rep->capacity; i++) {
            if (rep->text[i] == 0) {
                rep->length = i;
                return;
            }
        }
        rep->length = rep->capacity;
        rep->text[rep->length] = 0;
    }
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
