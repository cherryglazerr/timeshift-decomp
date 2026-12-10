#ifndef TYPES_SSLPARAMARRAY_H
#define TYPES_SSLPARAMARRAY_H
#include "../ap_alloc.h"
#include "SslParam.h"

// Growable SslParam array at sslCT_FUNC_BASE +0x34 (callers 00910030 ... 009100f0). Another
// instance of the array template behind IntArray / SslPtrArray. Placeholder name.
struct SslParamArray {
    SslParam *data;                             // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    void Insert(int index, const SslParam *src, int n); // 0090f3c0
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (SslParam *)apRealloc(data, n * sizeof(SslParam), 0, 0);
            capacity = n;
        }
    }
};

#endif
