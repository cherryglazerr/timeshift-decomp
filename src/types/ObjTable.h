#ifndef TYPES_OBJTABLE_H
#define TYPES_OBJTABLE_H
#include "TableObj.h"

// PLACEHOLDER: a table of TableObj lists (both accessors read a list through +0x84 and test the
// index against its count). Layout unknown.
struct ObjTable {
    int unk_00;
    int Count(int list);                        // 00951770 (placeholder name)
    TableObj *Get(int list, int i);             // 00951730 (placeholder name)
};

#endif
