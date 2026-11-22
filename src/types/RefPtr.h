#ifndef TYPES_REFPTR_H
#define TYPES_REFPTR_H
#include "RefCounted.h"


template <class T> struct RefPtr {
    T *p;
    void Reset()
    {
        if (RefCounted::Unref(p))
            delete p;
        p = 0;
    }
    RefPtr &operator=(const RefPtr &o)
    {
        Reset();
        p = static_cast<T *>(RefCounted::Ref(o.p));
        return *this;
    }
};

#endif
