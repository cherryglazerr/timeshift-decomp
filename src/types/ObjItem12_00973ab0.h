#ifndef TYPES_OBJITEM12_00973AB0_H
#define TYPES_OBJITEM12_00973AB0_H
#include "../ap_alloc.h"

// PLACEHOLDER element type of the ObjArray instance whose Resize is 00973ab0 (Truncate
// 00971740): 12 bytes, zeroed by its constructor, the destructor frees the block at +0x00.
struct ObjItem12_00973ab0 {
    void *block;                                // +0x00
    int unk_04;
    int unk_08;
    ObjItem12_00973ab0() : block(0), unk_04(0), unk_08(0) {}
    ~ObjItem12_00973ab0() { apFree(block); }
};

#endif
