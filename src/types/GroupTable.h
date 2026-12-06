#ifndef TYPES_GROUPTABLE_H
#define TYPES_GROUPTABLE_H
#include "Group.h"

// An array of Groups (00947d70). Placeholder name; +0x00 unknown.
struct GroupTable {
    int unk_00;                                 // +0x00
    Group *groups;                              // +0x04
    int count;                                  // +0x08
    void Remove(int id);                        // 00947d70 (placeholder name)
};

#endif
