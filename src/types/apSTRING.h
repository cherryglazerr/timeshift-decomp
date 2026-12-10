#ifndef TYPES_APSTRING_H
#define TYPES_APSTRING_H
#include <string.h>
#include "RegHandle.h"
#include "../ap_alloc.h"

// A refcounted string like SharedRef (same block, same empty-string init 00402a90) whose
// blocks come from the C-style heap: apMalloc(size, 0, 0) and apFree instead of operator
// new / delete (sslCT_FUNC::vf03 00910c70). Placeholder name; how it relates to SharedRef
// (dsTSTRING<char> with another allocator?) is not known.
struct apSTRING : RegHandle {
    apSTRING()
    {
        rep = 0;
        Register();
    }
    apSTRING(const apSTRING &o)
    {
        rep = o.rep;
        rep->refs++;
    }
    // From a C string: the empty string is shared, others get their own block.
    apSTRING(const char *s)
    {
        rep = 0;
        if (s == 0 || *s == 0) {
            apSTRING empty;
            rep = empty.rep;
            rep->refs++;
        } else {
            int len;
            for (len = 0; len < 0x7fffffff; len++)   // the game's loop shape (scratch probe)
                if (s[len] == 0)
                    break;
            int size = len + 16;
            SharedRep *r = (SharedRep *)apMalloc(size, 0, 0);
            r->refs = 1;
            r->length = len;
            r->capacity = size - 16;
            r->text[len] = 0;
            rep = r;
            memcpy(r->text, s, len);
        }
    }
    ~apSTRING() { Release(); }
    const char *CStr() const { return rep->text; }    // as SharedRef's (Gen_00d1e5d8 00924da0)
    void Release()
    {
        SharedRep *r = rep;
        if (--r->refs == 0)
            apFree(r);
    }
    apSTRING &operator=(const apSTRING &o)      // as SharedRef's (00910870)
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
