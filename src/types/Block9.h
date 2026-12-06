#ifndef TYPES_BLOCK9_H
#define TYPES_BLOCK9_H

// Nine zero-initialised dwords (constructor 009a4250, out of line; three of them start
// FrameState, 00939fc0). Placeholder name; possibly a 3x3 matrix.
struct Block9 {
    int unk_00[9];                              // +0x00
    Block9();                                   // 009a4250
};

#endif
