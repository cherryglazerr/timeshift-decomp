#ifndef TYPES_LEAFTEXARRAY_H
#define TYPES_LEAFTEXARRAY_H

// One tree leaf's texture data (28 bytes). Placeholder name; members only as far as used.
struct LeafTexel {
    int unk_00[4];                              // +0x00 unknown
    float v;                                    // +0x10
    float u;                                    // +0x14
    int unk_18;                                 // +0x18 unknown
};

// Counted array of LeafTexel (vidSTREAM_DATA +0x18). Placeholder name.
struct LeafTexArray {
    int unk_00[5];                              // +0x00 unknown
    LeafTexel *items;                           // +0x14
    int count;                                  // +0x18
};

#endif
