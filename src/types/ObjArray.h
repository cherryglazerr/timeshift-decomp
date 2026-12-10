#ifndef TYPES_OBJARRAY_H
#define TYPES_OBJARRAY_H
#include "../ap_alloc.h"
#include "../placement_new.h"

// PLACEHOLDER name: a third growable-array template, {data, count, capacity} with apRealloc
// like ApArray, for elements with a constructor and a destructor. Truncate is out of line
// (00971740 for ObjItem12_00973ab0); SetCapacity calls it unconditionally before the realloc,
// while Resize destroys the cut elements with its own loop (00973ab0). Both are near: the game
// computes each element's address and then loads from it (`add eax, edi / mov eax, [eax]`)
// where cl folds the add into the load (the 00780670 wall).
template <class T>
struct ObjArray {
    T *data;                                    // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08

    void Truncate(int n);
    void SetCapacity(int n)
    {
        if (n > capacity) {
            Truncate(n);
            data = (T *)apRealloc(data, n * sizeof(T), 0, 0);
            capacity = n;
        }
    }
    void Resize(int n);
};

template <class T>
void ObjArray<T>::Truncate(int n)
{
    if (n < count) {
        for (int i = n; i < count; i++)
            data[i].~T();
        count = n;
    }
}

template <class T>
void ObjArray<T>::Resize(int n)
{
    if (n < count) {
        for (int i = n; i < count; i++)
            data[i].~T();
        count = n;
    } else if (n > count) {
        SetCapacity(n);
        for (int i = count; i < n; i++)
            new (&data[i]) T();
        count = n;
    }
}

#endif
