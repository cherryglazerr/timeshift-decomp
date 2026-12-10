#ifndef TYPES_KINDVEC_H
#define TYPES_KINDVEC_H
#include "Vec3.h"

struct Range;

// A kind byte and a vector, written by Save (00982180; the vector only for kinds 1-3).
// Placeholder name.
struct KindVec {
    unsigned char kind;                         // +0x00
    unsigned char unk_01[3];                    // +0x01
    Vec3 v;                                     // +0x04
    void Save(Range *r);                        // 00982180 (placeholder name)
};

#endif
