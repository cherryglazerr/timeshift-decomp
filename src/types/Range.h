#ifndef TYPES_RANGE_H
#define TYPES_RANGE_H

// 00935760
struct Range {
    int unk_00;
    int start;                                  // +0x04
    int end;                                    // +0x08
    int unk_0c[4];
    unsigned f0 : 1, keep : 1;                  // +0x1c
    void Clear();                               // 009350e0
    void Reset();
};

#endif
