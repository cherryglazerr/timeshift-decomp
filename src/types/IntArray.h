#ifndef TYPES_INTARRAY_H
#define TYPES_INTARRAY_H

struct IntArray {
    int *data;                                  // +0x00
    int count;                                  // +0x04
    void Insert(int index, const int *src, int n);   // 0046bba0
    void PushBack(const int &v) { Insert(count, &v, 1); }
};

#endif
