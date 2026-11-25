#ifndef TYPES_ELEM48ARRAY_H
#define TYPES_ELEM48ARRAY_H
#include "Elem48.h"

extern "C" void *ResourceRealloc(void *p, int size, int a, int b);   // 007e4680 (cdecl)


struct Elem48Array {
    Elem48 *data;                               // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    void Insert(int index, const Elem48 *src, int n);    // 00939500
    Elem48 *Add(const Elem48 *e);
    // Grow the block to n elements; count is cut when n is smaller.
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (Elem48 *)ResourceRealloc(data, n * sizeof(Elem48), 0, 0);
            capacity = n;
        }
    }
};

#endif
