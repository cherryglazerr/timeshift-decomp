#ifndef TYPES_TABLEUSER_H
#define TYPES_TABLEUSER_H
#include "ObjTable.h"

// PLACEHOLDER: an unknown class (no vtable reference) holding an ObjTable at +0x04.
struct TableUser {
    int unk_00;
    ObjTable *table;                            // +0x04

    int FindPoint(Vec3 *out);                   // 00962140 (placeholder name)
};

#endif
