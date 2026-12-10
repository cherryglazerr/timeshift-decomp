#ifndef TYPES_SAVEOBJ_H
#define TYPES_SAVEOBJ_H
#include "SaveBody.h"
#include "SaveLink.h"

struct Range;

// An object whose state Save (0098a9d0) writes to a stream: flag bit 0, the body's position
// and float, and the float of the first link present, quantised. Placeholder name.
struct SaveObj {
    int unk_00;                                 // +0x00 unknown
    unsigned char flags;                        // +0x04 (bit 0 written)
    unsigned char unk_05[3];                    // +0x05
    SaveBody *body;                             // +0x08
    int unk_0c[5];                              // +0x0c unknown
    SaveLink *linkA;                            // +0x20
    int unk_24[2];                              // +0x24 unknown
    SaveLink *linkB;                            // +0x2c
    void Save(Range *r);                        // 0098a9d0 (placeholder name)
};

#endif
