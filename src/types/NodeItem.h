#ifndef TYPES_NODEITEM_H
#define TYPES_NODEITEM_H

// An item of NodeSet::items. Placeholder name; members only as far as used.
struct NodeItem {
    int unk_00[2];                              // +0x00 unknown
    int unk_08;                                 // +0x08 (Gen_00d1e5d8::vf36 tests the first item's)
    int unk_0c[39];                             // +0x0c unknown
    unsigned char kind;                         // +0xa8 (6: excluded by Gen_00d1e5d8::vf02)
    unsigned char unk_a9[3];                    // +0xa9 unknown
    int unk_ac[44];                             // +0xac unknown
    float unk_15c;                              // +0x15c (Gen_00d1e5d8 slot 26 sets both)
    float unk_160;                              // +0x160
};

#endif
