#ifndef TYPES_G_H
#define TYPES_G_H
#include "Vec3.h"


// 004326b0
struct G {
    int unk_00;
    int unk_04;
    Vec3 v;                                     // +0x08
    void GetVec(Vec3 *out);
};

#endif
