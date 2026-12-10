#ifndef TYPES_RECENTENTRY_H
#define TYPES_RECENTENTRY_H

// A 12-byte entry of RecentList: two ints and a float that starts at -1 (0095f450).
// Placeholder name.
struct RecentEntry {
    int unk_00;                                 // +0x00
    int unk_04;                                 // +0x04
    float unk_08;                               // +0x08 (-1 when pushed)
};

#endif
