#ifndef TYPES_SNDINFOLIST_H
#define TYPES_SNDINFOLIST_H
#include "SndInfoEntry.h"

// The array snd::INFO_ITERATOR_IMPL walks (00787e00, 00787e20).
struct SndInfoList {
    SndInfoEntry *data;                         // +0x00
    int count;                                  // +0x04
};

#endif
