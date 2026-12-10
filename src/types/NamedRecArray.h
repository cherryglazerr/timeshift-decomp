#ifndef TYPES_NAMEDRECARRAY_H
#define TYPES_NAMEDRECARRAY_H
#include "NamedRec.h"
#include "NamedRecCompare.h"

// A sorted array of NamedRec pointers (00963000 binary-searches it). Placeholder name.
struct NamedRecArray {
    NamedRec **data;                            // +0x00
    int count;                                  // +0x04
    int Find(const char *const &name, NamedRecCompare cmp);   // 00963000 (placeholder name)
};

#endif
