#ifndef TYPES_SND_FMOD_SYSTEM_H
#define TYPES_SND_FMOD_SYSTEM_H
#include "../vpad.h"
#include "snd_FMOD_VECTOR.h"

// The FMOD system object snd::SYSTEM_FMOD holds (+0x14), called through its vtable with the
// object pushed (__stdcall). Only the slots used so far; names after the FMOD API calls they
// match by arguments.
struct snd_FMOD_SYSTEM {
    VPAD10(a) VPAD10(b) VPAD10(c)
    virtual long __stdcall set3DListenerAttributes(int listener, const snd_FMOD_VECTOR *pos,
                                                   const snd_FMOD_VECTOR *vel, const snd_FMOD_VECTOR *forward,
                                                   const snd_FMOD_VECTOR *up);              // slot 30
    virtual long __stdcall get3DListenerAttributes(int listener, snd_FMOD_VECTOR *pos, snd_FMOD_VECTOR *vel,
                                                   snd_FMOD_VECTOR *forward, snd_FMOD_VECTOR *up);  // slot 31
};

#endif
