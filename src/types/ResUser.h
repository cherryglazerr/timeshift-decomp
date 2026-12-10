#ifndef TYPES_RESUSER_H
#define TYPES_RESUSER_H
#include "ResHolder.h"


// 009849a0
struct ResUser {
    int unk_00[10];
    ResHolder *res;                             // +0x28
    void ReleaseHandle();
    void ReleaseItems();                        // 00987600 (placeholder name)
    int ApplyItems(int a);                      // 00987680 (placeholder name)
    ResItem *FindItem(ResItem *after, unsigned int kinds, int key);  // 00987850 (placeholder name)
};

#endif
