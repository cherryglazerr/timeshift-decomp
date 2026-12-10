#ifndef TYPES_KEYTIMEBUF_H
#define TYPES_KEYTIMEBUF_H
#include "../ap_alloc.h"

// The owned block at the start of KeyTime: zeroed on construction and freed explicitly
// (apFree) by 00963ec0, which has no unwind code, so the type has no destructor.
// Placeholder name; probably an array.
struct KeyTimeBuf {
    void *data;                                 // +0x00
    int unk_04;                                 // +0x04
    int unk_08;                                 // +0x08
    int unk_0c;                                 // +0x0c
    KeyTimeBuf() : data(0), unk_04(0), unk_08(0), unk_0c(0) {}
    void Free() { apFree(data); }
};

#endif
