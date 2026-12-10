#ifndef TYPES_RESHOLDER_H
#define TYPES_RESHOLDER_H
#include "ResItem.h"

struct ResHolder {
    int unk_00[41];
    ResItem **handle;                           // +0xa4: the items, a heap block (freed with apFree
                                                // by ResUser::ReleaseHandle 009849a0)
    short count;                                // +0xa8 (items in use; 00987600)
};

#endif
