#ifndef TYPES_STATBLOCK_H
#define TYPES_STATBLOCK_H

// 00500140 (this in eax)
struct StatBlock {
    int unk_00[44];
    int counts[3];                              // +0xb0
    void ResetCounts();
};

#endif
