#ifndef TYPES_INTARRAY_H
#define TYPES_INTARRAY_H

struct IntArray {
    int *data;                                  // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    void Insert(int index, const int *src, int n);   // 0046bba0
    void Realloc(int n);                        // 00417bc0: resize the block to n elements
    void Resize(int n, const int *fill);        // 00798da0: grow with copies of *fill, or cut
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
    void PushBack(const int &v) { Insert(count, &v, 1); }
};

#endif
