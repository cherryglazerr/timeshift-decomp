#ifndef TYPES_REC64_H
#define TYPES_REC64_H

// A 64-byte element of Rec64Table (copied whole, rep movsd x16; 00973f70). Placeholder name
// (a 4x4 matrix would fit).
struct Rec64 {
    int unk_00[16];                             // +0x00 unknown
};

#endif
