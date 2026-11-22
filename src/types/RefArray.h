#ifndef TYPES_REFARRAY_H
#define TYPES_REFARRAY_H
#include "RefPtr.h"


template <class T> struct RefArray {
    RefPtr<T> *items;                           // +0x00
    int count;                                  // +0x04
};

#endif
