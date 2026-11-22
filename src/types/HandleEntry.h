#ifndef TYPES_HANDLEENTRY_H
#define TYPES_HANDLEENTRY_H
#include "RefHandle.h"


// 8-byte element of the array destroyed by 004024f0.
struct HandleEntry {
    RefHandle handle;                           // +0x00
    int unk_04;
};

#endif
