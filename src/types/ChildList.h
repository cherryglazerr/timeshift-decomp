#ifndef TYPES_CHILDLIST_H
#define TYPES_CHILDLIST_H
#include "MarkFlags.h"

// Up to four attached objects (00682a20).
struct ChildList {
    int count;                                  // +0x00
    MarkFlags *items[4];                        // +0x04
};

#endif
