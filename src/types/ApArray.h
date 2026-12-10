#ifndef TYPES_APARRAY_H
#define TYPES_APARRAY_H
#include <string.h>
#include "../ap_alloc.h"
#include "../placement_new.h"

// The growable array template behind IntArray (0046bba0), SslPtrArray, SslParamArray,
// Rec32Array and Rec12Array: {data, count, capacity}, blocks from apRealloc. Its modules are
// built without /arch:SSE (the capacity clamp is jg / mov). PLACEHOLDER name: the template's
// real name is unknown. The hand-written array types above are earlier instances written out
// before this template existed; folding them into it is left for the rename pass.
// Instances whose element type is unknown use placeholder element types (ApArrayItems.h).
template <class T>
struct ApArray {
    T *data;                                    // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08

    // Grow the block to n elements; count is cut when n is smaller.
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            data = (T *)apRealloc(data, n * sizeof(T), 0, 0);
            capacity = n;
        }
    }

    // Set the count to n, growing the block when needed (elements without constructors; the
    // empty branch gives the game's jl / jle pair, as in IntArray::Resize 00798da0).
    void Resize(int n)
    {
        if (n < count) {
        } else if (n > count) {
            SetCapacity(n);
        }
        count = n;
    }

    // Shrink (or grow) the block to exactly count elements (BlockPool::Reset 009b98b0).
    void Compact()
    {
        int n = count;
        if (n != capacity) {
            data = (T *)apRealloc(data, n * sizeof(T), 0, 0);
            capacity = n;
        }
    }

    // Exchange the contents with o field by field (ItemDoubleBuffer::Flip 009b8500).
    void Swap(ApArray &o)
    {
        T *d = data;
        data = o.data;
        o.data = d;
        int c = count;
        count = o.count;
        o.count = c;
        int cap = capacity;
        capacity = o.capacity;
        o.capacity = cap;
    }

    // Insert n copies of *src at index (src may point into this array, so it is read before
    // the block moves).
    void Insert(int index, const T *src, int n);

    // Insert n elements copied from src (which may point into this array).
    void InsertRange(int index, const T *src, int n);

    // Insert v into the sorted array (binary search with cmp, passed by value: an empty object
    // in a stack slot). On an equal element, mode 0 overwrites it, 1 keeps it, 3 inserts
    // before it; other modes return -1. Returns the index. NOT MATCHED: 009485b0 (batch27, near)
    // has the folded-element-load wall (the game loads data[mid] through lea + mov) and keeps
    // data / v.key in memory across the loop.
    template <class C>
    int InsertSorted(C cmp, const T &v, int mode)
    {
        int lo = 0;
        int hi = count;
        while (lo != hi) {
            int mid = (lo + hi) >> 1;
            int c = cmp(data[mid], v);
            if (c > 0) {
                hi = mid;
            } else if (c < 0) {
                lo = mid + 1;
            } else {
                switch (mode) {
                case 0:
                    data[mid] = v;
                    return mid;
                case 1:
                    return mid;
                case 3:
                    Insert(mid, &v, 1);
                    return mid;
                }
                return -1;
            }
        }
        Insert(lo, &v, 1);
        return lo;
    }
};

template <class T>
void ApArray<T>::Insert(int index, const T *src, int n)
{
    if (n == 0)
        return;
    if (capacity < count + n) {
        T v = *src;
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
        memmove(&data[index + n], &data[index], (count - index) * sizeof(T));
        for (int i = index; i < index + n; i++)
            new (&data[i]) T(v);
    } else {
        memmove(&data[index + n], &data[index], (count - index) * sizeof(T));
        for (int i = index; i < index + n; i++)
            new (&data[i]) T(*src);
    }
    count += n;
}

template <class T>
void ApArray<T>::InsertRange(int index, const T *src, int n)
{
    if (n == 0)
        return;
    T *old = data;
    if (capacity < count + n) {
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
    }
    if (src >= old && src < old + count)
        src += data - old;
    memmove(&data[index + n], &data[index], (count - index) * sizeof(T));
    for (int i = index; i < index + n; i++, src++)
        new (&data[i]) T(*src);
    count += n;
}

#endif
