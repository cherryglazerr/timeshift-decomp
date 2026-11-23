#ifndef TYPES_SND_BANK_H
#define TYPES_SND_BANK_H
#include "snd_SOUND_DESC.h"

// The sound bank whose pointer is at 0107f8e8 (snd::BUFFER_FMOD::GetTime).
struct snd_BANK {
    int unk_00[25];
    snd_SOUND_DESC *sounds;                     // +0x64
};

#endif
