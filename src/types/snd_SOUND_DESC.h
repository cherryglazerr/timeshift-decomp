#ifndef TYPES_SND_SOUND_DESC_H
#define TYPES_SND_SOUND_DESC_H

// One sound description (28 bytes) in the table at snd_BANK +0x64 (snd::BUFFER_FMOD::GetTime).
struct snd_SOUND_DESC {
    int unk_00[4];
    int type;                                   // +0x10: 1 = fixed length
    int unk_14;                                 // +0x14
    int length;                                 // +0x18
};

#endif
