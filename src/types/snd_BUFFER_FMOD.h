#ifndef TYPES_SND_BUFFER_FMOD_H
#define TYPES_SND_BUFFER_FMOD_H
#include "snd_BUFFER.h"

namespace snd {

// snd::BUFFER_FMOD (RTTI .?AVBUFFER_FMOD@snd@@, base snd::BUFFER), vtable 00db782c.
class BUFFER_FMOD : public BUFFER {
public:
    virtual void Play();                                                  // 007bdd10
    virtual void Pause(bool pause);                                       // 007be310
    virtual void Stop(int how);                                           // 007be1a0
    virtual bool Set3DPanLevel(float level);                              // 007beab0
    virtual bool KeyOff();                                                // 007beb90
    virtual int GetTime();                                                // 007be390
    virtual int GetCurTime();                                             // 007be430
    virtual float GetVolume();                                            // 007be4b0
    virtual float GetPitch();                                             // 007be520
    virtual void SetVolume(float volume);                                 // 007be590
    virtual void SetPitch(float pitch);                                   // 007be620
    virtual void SetOcclusion(float direct, float reverb);                // 007bebf0
    virtual void GetOcclusion(float *direct, float *reverb);              // 007becc0
    virtual void SetPosVel(const Vec3 *pos, const Vec3 *vel);             // 007be770
    virtual void GetPosVel(Vec3 *pos, Vec3 *vel);                         // 007be8c0
    virtual void Update(float dt);                                        // 007bea50
    virtual ~BUFFER_FMOD();                     // slot 16: 00787d50 (deleting), 00787cf0
    virtual void Term();                                                  // 007be9e0

    void Prepare();                                                       // 00776c50
    void Advance(float dt);                                               // 00776cd0
    void UpdatePosVel(int chan);                                          // 007be6b0

    int channel;                                // +0x1c: FMOD channel
    int sound;                                  // +0x20: index into the bank's sounds
    Vec3 pos;                                   // +0x24 (SetPosVel / GetPosVel)
    Vec3 vel;                                   // +0x30
    float panLevel;                             // +0x3c
    int startTime;                              // +0x40 (timeGetTime)
    int unk_44;                                 // +0x44
    float unk_48;                               // +0x48
    int stream;                                 // +0x4c
};

}

#endif
