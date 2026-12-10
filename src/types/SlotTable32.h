#ifndef TYPES_SLOTTABLE32_H
#define TYPES_SLOTTABLE32_H

// 32 pointer slots and a few fields at +0x3a0 (constructor 00949470: slots 0, +0x3a0 -1, the
// rest 0). Placeholder name.
struct SlotTable32 {
    void *slots[32];                            // +0x00
    int unk_80[200];                            // +0x80 unknown
    int unk_3a0;                                // +0x3a0 (-1 after Reset)
    int unk_3a4;                                // +0x3a4
    int unk_3a8;                                // +0x3a8
    int unk_3ac;                                // +0x3ac
    SlotTable32();                              // 00949470
};

#endif
