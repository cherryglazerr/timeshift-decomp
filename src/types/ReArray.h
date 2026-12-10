#ifndef TYPES_REARRAY_H
#define TYPES_REARRAY_H
#include "../placement_new.h"

// The second growable-array template: {data, count, capacity} like ApArray, but the block is
// resized by an out-of-line Realloc member (IntArray's 00417bc0; 004ebb70's is 004ec540, which
// allocates with operator new / frees through 007f5290). IntArray (0046bba0, 00798da0) is the
// int instance written out by hand. PLACEHOLDER name.
template <class T>
struct ReArray {
    T *data;                                    // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08

    void Realloc(int n);                        // resize the block to n elements (out of line)
    // Grow the block to n elements; count is cut when n is smaller.
    void SetCapacity(int n)
    {
        if (n > capacity) {
            if (n < count)
                count = n;
            Realloc(n);
            capacity = n;
        }
    }
    // Set the count to n, constructing new elements as copies of *fill.
    void Resize(int n, const T *fill)
    {
        if (n < count) {
        } else if (n > count) {
            if (n > capacity) {
                T v = *fill;
                SetCapacity(n);
                for (int i = count; i < n; i++)
                    new (&data[i]) T(v);
            } else {
                for (int i = count; i < n; i++)
                    new (&data[i]) T(*fill);
            }
        }
        count = n;
    }
};

#endif
