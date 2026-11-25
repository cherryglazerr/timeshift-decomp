#ifndef TYPES_SND_BUFFER_H
#define TYPES_SND_BUFFER_H
#include "SharedRef.h"
#include "Vec3.h"

namespace snd {

// Bits of snd::BUFFER::flags as BUFFER_FMOD uses them.
enum {
    SNDBUF_CREATED  = 0x001,
    SNDBUF_BIT1     = 0x002,
    SNDBUF_PAUSED   = 0x004,
    SNDBUF_INACTIVE = 0x008,                    // no FMOD channel calls
    SNDBUF_BIT6     = 0x040,
    SNDBUF_BIT7     = 0x080,
    SNDBUF_PLAYING  = 0x100
};

// snd::BUFFER (RTTI .?AVBUFFER@snd@@), vtable 00db76dc: abstract; its destructor is
// slot 16 (00787b60). Slot names from the BUFFER_FMOD warning strings.
class BUFFER {
public:
    virtual void Play() = 0;
    virtual void Pause(bool pause) = 0;
    virtual void Stop(int how) = 0;
    virtual bool Set3DPanLevel(float level) = 0;
    virtual bool KeyOff() = 0;
    virtual int GetTime() = 0;
    virtual int GetCurTime() = 0;
    virtual float GetVolume() = 0;
    virtual float GetPitch() = 0;
    virtual void SetVolume(float volume) = 0;
    virtual void SetPitch(float pitch) = 0;
    virtual void SetOcclusion(float direct, float reverb) = 0;
    virtual void GetOcclusion(float *direct, float *reverb) = 0;
    virtual void SetPosVel(const Vec3 *pos, const Vec3 *vel) = 0;
    virtual void GetPosVel(Vec3 *pos, Vec3 *vel) = 0;
    virtual void Update(float dt) = 0;
    virtual ~BUFFER() {}
    virtual void Term() = 0;

    // Accessors: IsCreated() tests the byte in memory, the shift accessors reload the word.
    bool IsCreated() const { return (flags & SNDBUF_CREATED) != 0; }
    bool IsBit1() const { return (flags >> 1) & 1; }
    bool IsInactive() const { return (flags >> 3) & 1; }
    bool IsBit4() const { return (flags >> 4) & 1; }
    bool IsBit5() const { return (flags >> 5) & 1; }
    bool IsBit6() const { return (flags >> 6) & 1; }
    bool IsBit7() const { return (flags >> 7) & 1; }
    bool IsBit14() const { return (flags >> 14) & 1; }

    unsigned flags;                             // +0x04
    SharedRef name;                             // +0x08
    int unk_0c;                                 // +0x0c
    float unk_10;                               // +0x10
    float unk_14;                               // +0x14
    int unk_18;                                 // +0x18
};

}

#endif
