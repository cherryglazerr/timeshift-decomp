#ifndef TYPES_SNDINFO_H
#define TYPES_SNDINFO_H

// What snd::ITERATOR_IMPL::GetInfo fills (0078c610). Placeholder name.
struct SndInfo {
    bool is3D;                                  // +0x00 (FMOD mode bit 4; 1 when the mode is unknown)
    int length;                                 // +0x04
    int unk_08;                                 // +0x08 (FMOD info +0x14)
};

#endif
