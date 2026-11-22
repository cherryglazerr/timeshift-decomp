#ifndef TYPES_DIRTYBITS_H
#define TYPES_DIRTYBITS_H

// A fixed bit set, one bit per shader constant register (007c3970).
template <int N> struct DirtyBits {
    unsigned int words[N];
    bool Test(int i) const { return (words[i >> 5] & (1 << (i & 31))) != 0; }
    void Clear(int i) { words[i >> 5] &= ~(1 << (i & 31)); }
};

#endif
