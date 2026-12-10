#ifndef TYPES_REC64ARRAY_H
#define TYPES_REC64ARRAY_H
#include "../ap_alloc.h"
#include "Rec64.h"

// Growable Rec64 array (Rec64Table +0x10; Remap 00973f70 builds a new one on the stack).
// Another instance of the array template behind IntArray. Placeholder name.
struct Rec64Array {
    Rec64 *data;                                // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    Rec64Array() : data(0), count(0), capacity(0) {}
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (Rec64 *)apRealloc(data, n * sizeof(Rec64), 0, 0);
            capacity = n;
        }
    }
};

#endif
