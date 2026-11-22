#ifndef TYPES_TRI_H
#define TYPES_TRI_H
#include "Vec3.h"


// A triangle stored as three points at +4 (0062aa20).
struct Tri {
    int unk_00;
    Vec3 p[3];                                  // +0x04
};

#endif
