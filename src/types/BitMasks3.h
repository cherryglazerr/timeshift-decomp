#ifndef TYPES_BITMASKS3_H
#define TYPES_BITMASKS3_H

// Three sizes and the interleaved bit masks of their axes (Init 009b2880 hands out the bits
// round-robin while an axis still has room). Placeholder name.
struct BitMasks3 {
    unsigned int nx;                            // +0x00
    unsigned int ny;                            // +0x04
    unsigned int nz;                            // +0x08
    unsigned int mx;                            // +0x0c
    unsigned int my;                            // +0x10
    unsigned int mz;                            // +0x14
    int unk_18;                                 // +0x18
    int unk_1c;                                 // +0x1c
    int unk_20;                                 // +0x20
    void Init(unsigned int x, unsigned int y, unsigned int z);  // 009b2880 (placeholder name)
};

#endif
