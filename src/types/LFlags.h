#ifndef TYPES_LFLAGS_H
#define TYPES_LFLAGS_H

// Flag word of L (+0x0c). Bit 1: row 3 not owned; bit 4: row 4 not owned; bit 6: buffer set
// not owned; bits 12-14: rows 0-2 not owned; bits 15-19: blocks 0-4 not owned; bits 20-:
// rows 5- not owned; bit 28: has data.
struct LFlags {
    unsigned int bits;
    void Clear(unsigned int mask) { bits &= ~mask; }
    void Set(unsigned int mask) { bits |= mask; }
};

#endif
