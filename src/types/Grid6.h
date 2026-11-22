#ifndef TYPES_GRID6_H
#define TYPES_GRID6_H
#include "Cell6.h"


// 0097eb50
struct Grid6 {
    int unk_00;
    Cell6 *cells;                               // +0x04
    int unk_08;
    int unk_0c;
    int width;                                  // +0x10
    void Set(int x, int y, const Cell6 &v);
};

#endif
