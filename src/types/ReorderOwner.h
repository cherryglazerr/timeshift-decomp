#ifndef TYPES_REORDEROWNER_H
#define TYPES_REORDEROWNER_H
#include "ApArray.h"

// The object whose method 00942110 (caller 009423f0) reorders several parallel streams by one
// index list, through four instances of the Permute member template (00942090 4-byte,
// 00941f70 8-byte, 00941b30 12-byte, 00941ff0 16-byte elements). Placeholder name; next to the
// L / vidODQ mesh code, so the streams are probably vertex data.
struct ReorderOwner {
    // v[i] = old v[order[i]] for every i, through a temporary copy freed explicitly (no
    // destructor, no unwind code). `this` is not read.
    template <class T>
    void Permute(const ApArray<unsigned short> *order, T *v)
    {
        int n = order->count;
        ApArray<T> tmp = {0, 0, 0};
        tmp.Resize(n);
        for (int i = 0; i < n; i++)
            tmp.data[i] = v[i];
        for (int i = 0; i < n; i++)
            v[i] = tmp.data[order->data[i]];
        apFree(tmp.data);
    }
};

#endif
