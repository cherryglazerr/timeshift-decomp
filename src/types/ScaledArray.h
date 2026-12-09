#ifndef TYPES_SCALEDARRAY_H
#define TYPES_SCALEDARRAY_H

// An array block (data/count/capacity, as IntArray) followed by two sets of five floats that
// Reset (0093d340) sets to 1. Placeholder name; element type unknown.
struct ScaledArray {
    void *data;                                 // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
    float unk_0c[5];                            // +0x0c (1 after Reset)
    float unk_20[5];                            // +0x20 (1 after Reset)
    void Reset();                               // 0093d340 (placeholder name)
};

#endif
