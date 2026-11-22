#ifndef TYPES_KEYMASKARRAY_H
#define TYPES_KEYMASKARRAY_H

// Button mask per key (bits 0-9 and 27-28 in use).
struct KeyMaskArray {
    unsigned int *masks;                        // +0x00
    int count;                                  // +0x04
    int IsBound(int i) const
    {
        if (count == 0 || i == -1 || i < 0 || i >= count)
            return 0;
        return (masks[i] & 0x180003ff) != 0;
    }
    bool HasButton(int i, int b) const
    {
        return b >= 0 && i >= 0 && i < count && (masks[i] & (1 << b)) != 0;
    }
};

#endif
