#ifndef TYPES_REC12ARRAY_H
#define TYPES_REC12ARRAY_H
#include "../ap_alloc.h"
#include "Rec12.h"

// Growable Rec12 array (InsertRange 009a2190, called from 009a2aa0 and 009a2b80). Another
// instance of the array template behind IntArray. Placeholder name.
struct Rec12Array {
    Rec12 *data;                                // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    void InsertRange(int index, const Rec12 *src, int n);  // 009a2190
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (Rec12 *)apRealloc(data, n * sizeof(Rec12), 0, 0);
            capacity = n;
        }
    }
};

#endif
