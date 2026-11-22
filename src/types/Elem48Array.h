#ifndef TYPES_ELEM48ARRAY_H
#define TYPES_ELEM48ARRAY_H
#include "Elem48.h"


struct Elem48Array {
    Elem48 *data;                               // +0x00
    int count;                                  // +0x04
    void Insert(int index, const Elem48 *src, int n);    // 00939500
    Elem48 *Add(const Elem48 *e);
};

#endif
