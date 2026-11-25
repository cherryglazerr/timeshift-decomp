#ifndef TYPES_TXMFLAGS_H
#define TYPES_TXMFLAGS_H

// State bits of a txmTEXTURE (+0x20). The constructor takes the whole word by value.
// Changed through the inline Set / Clear helpers: the game does one read-modify-write
// per call, while bitfield stores or |= / &= written inline get merged by cl.
enum {
    TXM_KEEP_IMAGE = 0x00000080,                // bit 7: keep a copy of the source image
    TXM_BIT16      = 0x00010000,                // bit 16: tested by the constructor
    TXM_FROM_FILE  = 0x00200000,                // bit 21: name is a file name (vf06, vf08)
    TXM_BIT25      = 0x02000000,
    TXM_LOADED     = 0x08000000,                // bit 27: set by Create on success
    TXM_BIT29      = 0x20000000,
    TXM_BIT30      = 0x40000000,
    TXM_IMAGE_SET  = 0x80000000                 // bit 31: set when SetImage replaces the image
};

struct txmFLAGS {
    unsigned bits;                              // +0x00

    void Set(unsigned mask) { bits |= mask; }
    void Clear(unsigned mask) { bits &= ~mask; }
    bool IsBit16() const { return (bits >> 16) & 1; }
    bool IsBit20() const { return (bits >> 20) & 1; }
    bool IsLoaded() const { return (bits >> 27) & 1; }
    bool KeepsImage() const { return (bits >> 7) & 1; }
    bool FromFile() const { return (bits >> 21) & 1; }
};

#endif
