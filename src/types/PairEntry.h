#ifndef TYPES_PAIRENTRY_H
#define TYPES_PAIRENTRY_H

// A 28-byte entry of PairLists' arrays, keyed by (a, c); a = 0 marks it removed (009b83c0).
// Placeholder name.
struct PairEntry {
    int a;                                      // +0x00
    int unk_04;                                 // +0x04
    int c;                                      // +0x08
    int unk_0c[4];                              // +0x0c unknown
};

// An array of PairEntry (data, count, capacity). Placeholder name.
struct PairEntryArray {
    PairEntry *data;                            // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
};

// Two PairEntry arrays and the first index of the first one still in use (RemoveKey
// 009b83c0). Placeholder name.
struct PairLists {
    PairEntryArray first;                       // +0x00
    PairEntryArray second;                      // +0x0c
    int firstStart;                             // +0x18
    void RemoveKey(int a, int c);               // 009b83c0 (placeholder name)
};

#endif
