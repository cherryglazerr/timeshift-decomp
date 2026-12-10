#ifndef TYPES_BLOCKREC32_H
#define TYPES_BLOCKREC32_H

// A 32-byte record owning four C-heap blocks (+0x00, +0x0c, +0x14, +0x18), freed by
// BlockRec32List::Clear (00963430). Placeholder name.
struct BlockRec32 {
    void *unk_00;                               // +0x00
    int unk_04[2];                              // +0x04 unknown
    void *unk_0c;                               // +0x0c
    int unk_10;                                 // +0x10 unknown
    void *unk_14;                               // +0x14
    void *unk_18;                               // +0x18
    int unk_1c;                                 // +0x1c unknown
};

// A list of BlockRec32 (00963430, next to the KeyTime code at 009630c0). Placeholder name.
struct BlockRec32List {
    int unk_00;                                 // +0x00 unknown
    BlockRec32 *data;                           // +0x04
    int count;                                  // +0x08
    void Clear();                               // 00963430 (placeholder name)
};

#endif
