#ifndef TYPES_RINGBUFFER_H
#define TYPES_RINGBUFFER_H
#include "RingEntry.h"


// 0055a090
struct RingBuffer {
    int unk_00[4];
    RingEntry *items;                           // +0x10
    int capacity;                               // +0x14
    int unk_18;
    int start;                                  // +0x1c
    int unk_20;
    int count;                                  // +0x24
    RingEntry &At(int i) { return items[(start + i) % capacity]; }
    void NegateAll();
};

#endif
