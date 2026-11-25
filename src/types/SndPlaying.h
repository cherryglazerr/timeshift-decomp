#ifndef TYPES_SNDPLAYING_H
#define TYPES_SNDPLAYING_H
#include "SndInfoEntry.h"

// A playing sound as snd::PLAYING_ITERATOR_IMPL returns it (slot 5, 00787f30); slot 3
// (00787f20) returns the address of its info record.
struct SndPlaying {
    int unk_00[2];
    SndInfoEntry info;                          // +0x08
};

#endif
