#ifndef TYPES_REC32ARRAY_H
#define TYPES_REC32ARRAY_H
#include "../ap_alloc.h"
#include "Rec32.h"

// Growable Rec32 array (InsertRange 00914740, called from 00914c40 and 00915520). Another
// instance of the array template behind IntArray. Placeholder name.
struct Rec32Array {
    Rec32 *data;                                // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    void InsertRange(int index, const Rec32 *src, int n);  // 00914740
    void Insert(int index, const Rec32 *src, int n);       // 00914820 (n copies of *src)
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (Rec32 *)apRealloc(data, n * sizeof(Rec32), 0, 0);
            capacity = n;
        }
    }
};

#endif
