#ifndef TYPES_NAMEDRECCOMPARE_H
#define TYPES_NAMEDRECCOMPARE_H
#include <string.h>
#include "NamedRec.h"

// Order of NamedRec by name (passed by value, an empty object, to NamedRecArray::Find).
// Placeholder name.
struct NamedRecCompare {
    int operator()(const NamedRec *a, const char *b) const { return strcmp(a->name, b); }
};

#endif
