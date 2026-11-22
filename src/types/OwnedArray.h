#ifndef TYPES_OWNEDARRAY_H
#define TYPES_OWNEDARRAY_H

// A heap array that owns its elements: the destructor destroys every element and
// frees the block (004024f0, 00646060, 006dbfa0).
template <class T> struct OwnedArray {
    T *data;                                    // +0x00
    int count;                                  // +0x04
    ~OwnedArray()
    {
        for (int i = 0; i < count; i++)
            data[i].~T();
        operator delete(data);
    }
};

#endif
