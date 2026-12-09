#ifndef TYPES_KEYTIMECOMPARE_H
#define TYPES_KEYTIMECOMPARE_H
#include "KeyTime.h"

// Three-way order of KeyTime entries: id, then time (equal within 1e-4). Passed by value
// (an empty object in a stack slot) to KeyTimeArray::Find 009630c0. Placeholder name.
struct KeyTimeCompare {
    int operator()(const KeyTime *a, const KeyTime *b) const
    {
        if (a->id < b->id)
            return -1;
        if (a->id > b->id)
            return 1;
        float d = a->time - b->time;
        *(unsigned int *)&d &= 0x7fffffff;
        if (d < 0.0001f)
            return 0;
        if (a->time < b->time)
            return -1;
        return 1;
    }
};

#endif
