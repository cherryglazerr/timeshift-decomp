#ifndef TYPES_KEYTIME_H
#define TYPES_KEYTIME_H

// An entry of KeyTimeArray, sorted by id, then time (009630c0). Placeholder name.
struct KeyTime {
    int unk_00[4];                              // +0x00 unknown
    unsigned int id;                            // +0x10
    float time;                                 // +0x14 (equal within 1e-4)
};

#endif
