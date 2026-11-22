#ifndef TYPES_OWNEDBUFFER_H
#define TYPES_OWNEDBUFFER_H

// 004655c0: a heap block owned by pointer.
struct OwnedBuffer {
    int *data;                                  // +0x00
    ~OwnedBuffer() { delete data; }
};

#endif
