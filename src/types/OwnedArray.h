#ifndef TYPES_OWNEDARRAY_H
#define TYPES_OWNEDARRAY_H
#include <string.h>

// A heap array that owns its elements: the destructor destroys every element and
// frees the block (004024f0, 00646060, 006dbfa0, 00780670).
template <class T> struct OwnedArray {
    T *data;                                    // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08

    OwnedArray() : data(0), count(0), capacity(0) {}
    ~OwnedArray();
    // Destroys the first n elements and moves the rest down (007806b0).
    void RemoveFront(int n);
};

// Defined outside the class, so not implicitly inline: the game keeps them out of line
// (its modules are built with /Ob1, which inlines only functions declared inline).
template <class T> OwnedArray<T>::~OwnedArray()
{
    for (int i = 0; i < count; i++)
        data[i].~T();
    operator delete(data);
}

template <class T> void OwnedArray<T>::RemoveFront(int n)
{
    for (int i = 0; i < n; i++)
        data[i].~T();
    memmove(data, data + n, (count - n) * sizeof(T));
    count -= n;
}

#endif
