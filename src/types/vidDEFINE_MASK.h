#ifndef TYPES_VIDDEFINE_MASK_H
#define TYPES_VIDDEFINE_MASK_H

// A set of shader define ids (vidDEFINE_ID), 128 bits, passed by value (16 bytes).
struct vidDEFINE_MASK {
    unsigned int bits[4];                       // +0x00

    void Reset() { bits[0] = 0; bits[1] = 0; bits[2] = 0; bits[3] = 0; }
    unsigned int Has(int id) const { return bits[id >> 5] & (1 << (id & 31)); }
    void Set(int id) { bits[id >> 5] |= 1 << (id & 31); }
    void Clear(int id) { bits[id >> 5] &= ~(1 << (id & 31)); }
};

#endif
