#ifndef TYPES_L_H
#define TYPES_L_H
#include "P.h"


// 00463880
struct L {
    int unk_00[10];
    P *p;                                       // +0x28
    void Touch();
    void SetCell(int row, int col, int value);
};

#endif
