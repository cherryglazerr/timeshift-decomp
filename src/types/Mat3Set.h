#ifndef TYPES_MAT3SET_H
#define TYPES_MAT3SET_H

struct Range;

// Three blocks of nine floats (3x3 matrices?) read one float at a time by Load (009a5150).
// Placeholder name.
struct Mat3Set {
    float unk_00[9];                            // +0x00
    float unk_24[9];                            // +0x24
    float unk_48[9];                            // +0x48
    void Load(Range *r);                        // 009a5150 (placeholder name)
};

#endif
