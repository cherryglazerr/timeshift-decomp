#ifndef TYPES_SNDINFOENTRY_H
#define TYPES_SNDINFOENTRY_H

// One 28-byte sound info record: the element of SndInfoList (snd::INFO_ITERATOR_IMPL
// slot 3, 00787e20) and the record inside a playing sound (SndPlaying, +0x08).
struct SndInfoEntry {
    int unk_00[7];
};

#endif
