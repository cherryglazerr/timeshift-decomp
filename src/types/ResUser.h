#ifndef TYPES_RESUSER_H
#define TYPES_RESUSER_H
#include "ResHolder.h"


// 009849a0
struct ResUser {
    int unk_00[10];
    ResHolder *res;                             // +0x28
    void ReleaseHandle();
};

#endif
