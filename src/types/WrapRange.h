#ifndef TYPES_WRAPRANGE_H
#define TYPES_WRAPRANGE_H

// A value range on a circle (00950da0, 00951260): mode 0 runs from +0x44 up to +0x48 (the
// period), mode 1 down from +0x48 to +0x44. Class unknown (no vtable reaches the functions).
struct WrapRange {
    int unk_00[17];                             // +0x00
    float lo;                                   // +0x44
    float period;                               // +0x48 (the upper end)
    float wrap;                                 // +0x4c (> 0.5: wrap around instead of clamping)
    float span;                                 // +0x50
    float length;                               // +0x54 (at least 0.0001)
    int unk_58[10];                             // +0x58
    int mode;                                   // +0x80 (0 up, 1 down)
    int Contains(float v, float a, float b);    // 00950da0 (placeholder name)
    float Eval(float t);                        // 00951260 (placeholder name)
};

#endif
