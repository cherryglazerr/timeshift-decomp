#ifndef TYPES_LOOKUPSOURCE_H
#define TYPES_LOOKUPSOURCE_H

// Where a LookupTable without its own list takes its entry count from (+0x1d0; 00951560,
// 009515c0). Placeholder name; only the count is known.
struct LookupSource {
    int unk_00[4];                              // +0x00
    int count;                                  // +0x10
};

#endif
