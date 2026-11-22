#ifndef TYPES_ENTRYARRAY_H
#define TYPES_ENTRYARRAY_H
#include "Entry.h"


// 0058a930
struct EntryArray {
    Entry **data;                               // +0x00
    int count;                                  // +0x04
    int Find(Named *const &key) const;
};

#endif
