#ifndef TYPES_SND_FMOD_INFO_H
#define TYPES_SND_FMOD_INFO_H

// 36-byte block filled by FMOD 00a4c730 (snd::BUFFER_FMOD::GetTime / GetCurTime).
struct snd_FMOD_INFO {
    int unk_00;                                 // +0x00
    int curTime;                                // +0x04
    int time;                                   // +0x08
    int unk_0c[6];
};

#endif
