#ifndef TYPES_C_H
#define TYPES_C_H
#include "B.h"


// 00449d90
struct C {
    int unk_00[10];
    B *p;                                       // +0x28
    void SetPtrField(int v);
};

#endif
