#ifndef TYPES_KEYTIME_H
#define TYPES_KEYTIME_H
#include "KeyTimeBuf.h"

// An entry of KeyTimeArray, sorted by id, then time (009630c0). Placeholder name.
struct KeyTime {
    KeyTimeBuf buf;                             // +0x00 (owned block, 00963ec0)
    unsigned int id;                            // +0x10
    float time;                                 // +0x14 (equal within 1e-4)
};

#endif
