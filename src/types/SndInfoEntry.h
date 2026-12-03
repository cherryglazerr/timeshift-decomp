#ifndef TYPES_SNDINFOENTRY_H
#define TYPES_SNDINFOENTRY_H
#include "SndInfoSource.h"

// One 28-byte sound info record: the element of SndInfoList (snd::INFO_ITERATOR_IMPL
// slot 3, 00787e20) and the record inside a playing sound (SndPlaying, +0x08).
struct SndInfoEntry {
    int unk_00[2];                              // +0x00 unknown
    int id;                                     // +0x08 (passed to source->GetSound)
    SndInfoSource *source;                      // +0x0c
    int kind;                                   // +0x10 (1: length stored in the record)
    int unk_14;                                 // +0x14 unknown
    int length;                                 // +0x18
};

#endif
