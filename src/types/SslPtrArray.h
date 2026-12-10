#ifndef TYPES_SSLPTRARRAY_H
#define TYPES_SSLPTRARRAY_H
#include "../ap_alloc.h"

// Growable pointer array at sslCT_FUNC_BASE +0x28 (009109b0 searches it and inserts through
// Insert 0090fcc0). Another instance of the array template behind IntArray (0046bba0); here the
// block is resized with apRealloc inline. Element type unknown.
struct SslPtrArray {
    void **data;                                // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    void Insert(int index, void *const *src, int n);    // 0090fcc0
    // Insert n elements copied from src (which may point into this array). 0090fbf0, next to
    // Insert and called next to sslCT_FUNC_BASE code (009107c0, 00910a20); taken to be the same
    // instance (4-byte elements).
    void InsertRange(int index, void *const *src, int n);
    // Grow the block to n elements; count is cut when n is smaller.
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (void **)apRealloc(data, n * sizeof(void *), 0, 0);
            capacity = n;
        }
    }
};

#endif
