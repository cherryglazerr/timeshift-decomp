#ifndef TYPES_SND_SYSTEM_FMOD_H
#define TYPES_SND_SYSTEM_FMOD_H
#include "snd_SYSTEM.h"
#include "snd_FMOD_SYSTEM.h"
#include "snd_FMOD_VECTOR.h"
#include "Vec3.h"

namespace snd {

// snd::SYSTEM_FMOD (RTTI .?AVSYSTEM_FMOD@snd@@), vtable 00db77bc, base snd::SYSTEM, 26 slots.
// Only the slots and members matched so far; method names from the game's __FUNCTION__ strings.
class SYSTEM_FMOD : public SYSTEM {
public:
    virtual void SetListener(Vec3 pos, Vec3 vel, Vec3 fwd, Vec3 up);    // slot 19: 0078c0e0
    virtual void GetListener(snd_FMOD_VECTOR *pos, snd_FMOD_VECTOR *vel,
                             snd_FMOD_VECTOR *fwd, snd_FMOD_VECTOR *up); // slot 20: 0078c230
    int unk_08[3];                              // +0x08 unknown
    snd_FMOD_SYSTEM *fmod;                      // +0x14
    int unk_18[4];                              // +0x18 unknown
    Vec3 listenerPos;                           // +0x28 (set by SetListener)
};

}

#endif
