#ifndef TYPES_SLOTPOOL_H
#define TYPES_SLOTPOOL_H

// A 0x128-byte entry of SlotPool (used while +0x28 is not 0; 0095c6d0). Placeholder name.
struct SlotPoolEntry {
    int unk_00[10];                             // +0x00 unknown
    int used;                                   // +0x28
    int unk_2c[63];                             // +0x2c unknown
};

// An object with a table of 1000 SlotPoolEntry at +0x2acc (0095c6d0 walks it). Placeholder
// name.
struct SlotPool {
    int unk_00[2739];                           // +0x00 unknown
    SlotPoolEntry *entries;                     // +0x2acc
    SlotPoolEntry *NextUsed(SlotPoolEntry *after);  // 0095c6d0 (placeholder name)
};

#endif
