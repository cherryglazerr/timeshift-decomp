#ifndef TYPES_RESLIST_H
#define TYPES_RESLIST_H

// Cleared by 006a1450 (this in edi under LTCG).
struct ResList {
    int *items;                                 // +0x00
    int count;                                  // +0x04
    int unk_08[7];
    void Clear();                               // 006a1450
};

#endif
