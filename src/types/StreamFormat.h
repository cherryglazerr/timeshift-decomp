#ifndef TYPES_STREAMFORMAT_H
#define TYPES_STREAMFORMAT_H

// The vertex format of a StreamSource (+0x08). Placeholder name; members only as far as used.
struct StreamFormat {
    int unk_00[6];                              // +0x00 unknown
    unsigned char unk_18[2];                    // +0x18 unknown
    unsigned char stride;                       // +0x1a (vertex size in bytes)
};

#endif
