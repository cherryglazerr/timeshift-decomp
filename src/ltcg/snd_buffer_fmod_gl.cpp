// snd::BUFFER_FMOD (vtable 00db782c). Built with LTCG: the class's module is /GL (the
// constructor 00787c90 takes this in esi), and the plain build reuses the flags word and
// the constant 1 differently from the game. Every method first checks the calling thread
// (SND_CHECK_THREAD). The FMOD entry points are the game's FMOD build (middleware),
// named by address; stand-ins in nogl/snd_stubs.cpp.
#include "../types/snd_BUFFER_FMOD.h"
#include "../types/snd_SYSTEM.h"
#include "../types/snd_BANK.h"
#include "../types/snd_FMOD_INFO.h"
#include "../win32_api.h"

extern snd::SYSTEM *g_sndSystem;                // 0107f8b8
extern DWORD g_sndThread;                       // 0107f8e4
extern snd_BANK *g_sndBank;                     // 0107f8e8

void SndWarning(const char *fmt, ...);          // 007e9710

extern "C" int __stdcall fmod_00a4c730(int channel, int a, int b, snd_FMOD_INFO *info);
extern "C" int __stdcall fmod_00a4c760(int channel);
extern "C" int __stdcall fmod_00a4c790(int channel, int a);
extern "C" int __stdcall fmod_00a4c9a0(int channel, float volume);
extern "C" int __stdcall fmod_00a4c9d0(int channel, float *volume);
extern "C" int __stdcall fmod_00a4ca30(int channel, float *pitch);
extern "C" int __stdcall fmod_00a4ca60(int channel, bool pause);
extern "C" int __stdcall fmod_00a53140(int stream);
extern "C" int __stdcall fmod_00a4c7c0(int channel, const char *name, int *handle);
extern "C" int __stdcall fmod_00a4ca00(int channel, float pitch);
extern "C" int __stdcall fmod_00a4cbc0(int channel, float *direct, float *reverb);
extern "C" int __stdcall fmod_00a52fc0(int handle, float level);

#define SND_CHECK_THREAD(ret)                                                           \
    if ((g_sndSystem->flags & 1) && g_sndThread != GetCurrentThreadId()) {           \
        SndWarning("%s called from wrong thread, expecting 0x%x, i'm in 0x%x\n",          \
                   __FUNCTION__, g_sndThread, GetCurrentThreadId());                    \
        return ret;                                                                     \
    }

static inline bool IsFinite(float f)
{
    return (*(unsigned int *)&f & 0x7f800000) != 0x7f800000;
}

namespace snd {

// @match 007bdd10 108 ?Play@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::Play
void BUFFER_FMOD::Play()
{
    SND_CHECK_THREAD(;)
    Prepare();
    if (!IsBit7() && !IsBit6())
        fmod_00a4c760(channel);
    flags |= SNDBUF_PLAYING | SNDBUF_BIT1;
}

// @match 007be310 120 ?Pause@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::Pause
void BUFFER_FMOD::Pause(bool pause)
{
    SND_CHECK_THREAD(;)
    if (IsInactive())
        return;
    if (IsCreated())
        fmod_00a4ca60(channel, pause);
    if (pause)
        flags |= SNDBUF_PAUSED;
    else
        flags &= ~SNDBUF_PAUSED;
}

// @match 007beb90 91 ?KeyOff@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::KeyOff
bool BUFFER_FMOD::KeyOff()
{
    SND_CHECK_THREAD(false)
    if (IsCreated() && stream != 0)
        return fmod_00a53140(stream) ? false : true;
    return false;
}

// @match 007be390 155 ?GetTime@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::GetTime
int BUFFER_FMOD::GetTime()
{
    SND_CHECK_THREAD(1)
    snd_SOUND_DESC *d = &g_sndBank->sounds[sound];
    if (d->type == 1)
        return d->length;
    if (channel == 0 || IsInactive())
        return 1;
    snd_FMOD_INFO info;
    fmod_00a4c730(channel, 0, 0, &info);
    return info.time;
}

// @match 007be430 116 ?GetCurTime@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::GetCurTime
int BUFFER_FMOD::GetCurTime()
{
    SND_CHECK_THREAD(1)
    if (channel == 0 || IsInactive())
        return 1;
    snd_FMOD_INFO info;
    fmod_00a4c730(channel, 0, 0, &info);
    return info.curTime;
}

// @match 007be4b0 109 ?GetVolume@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::GetVolume
float BUFFER_FMOD::GetVolume()
{
    SND_CHECK_THREAD(0.0f)
    if (channel == 0 || IsInactive())
        return 0.0f;
    float volume = 0.0f;
    fmod_00a4c9d0(channel, &volume);
    return volume;
}

// @match 007be520 111 ?GetPitch@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::GetPitch
float BUFFER_FMOD::GetPitch()
{
    SND_CHECK_THREAD(0.0f)
    if (IsInactive() || !IsCreated())
        return 0.0f;
    float pitch = 0.0f;
    fmod_00a4ca30(channel, &pitch);
    return pitch;
}

// @match 007be590 134 ?SetVolume@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::SetVolume
void BUFFER_FMOD::SetVolume(float volume)
{
    SND_CHECK_THREAD(;)
    if (IsInactive() || !IsCreated())
        return;
    if (!IsFinite(volume))
        return;
    fmod_00a4c9a0(channel, volume);
}

// @match 007beab0 209 ?Set3DPanLevel@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::Set3DPanLevel
bool BUFFER_FMOD::Set3DPanLevel(float level)
{
    SND_CHECK_THREAD(false)
    panLevel = level;
    if (!IsCreated() || IsInactive())
        return IsBit6();
    int handle = 0;
    if (fmod_00a4c7c0(channel, "3d", &handle) != 0)
        return false;
    if (!IsFinite(level))
        return false;
    return fmod_00a52fc0(handle, level) ? false : true;
}

// @match 007be620 134 ?SetPitch@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::SetPitch
void BUFFER_FMOD::SetPitch(float pitch)
{
    SND_CHECK_THREAD(;)
    if (IsInactive() || !IsCreated())
        return;
    if (!IsFinite(pitch))
        return;
    fmod_00a4ca00(channel, pitch);
}

// @match 007becc0 105 ?GetOcclusion@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::GetOcclusion
void BUFFER_FMOD::GetOcclusion(float *direct, float *reverb)
{
    SND_CHECK_THREAD(;)
    if (fmod_00a4cbc0(channel, direct, reverb))
        *direct = *reverb = 0.0f;
}

// @match 007bea50 84 ?Update@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::Update
void BUFFER_FMOD::Update(float dt)
{
    SND_CHECK_THREAD(;)
    Advance(dt);
}

// @match 007be9e0 100 ?Term@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::Term
void BUFFER_FMOD::Term()
{
    SND_CHECK_THREAD(;)
    if (IsCreated() && !IsInactive()) {
        fmod_00a4c790(channel, 0);
        channel = 0;
    }
    flags = 0;
}

// ---------------------------------------------------------------------------
// Stand-ins for the slots not reconstructed (not compared); the LTCG link needs the
// whole vtable.

void BUFFER_FMOD::Stop(int) {}
void BUFFER_FMOD::SetOcclusion(float, float) {}
void BUFFER_FMOD::SetPosVel(const Vec3 *, const Vec3 *) {}
void BUFFER_FMOD::GetPosVel(Vec3 *, Vec3 *) {}

// @match 00787d50 28 ??_GBUFFER_FMOD@snd@@ snd::BUFFER_FMOD::`scalar deleting destructor'
// @match 00787cf0 95 ??1BUFFER_FMOD@snd@@UAE@XZ snd::BUFFER_FMOD::~BUFFER_FMOD
BUFFER_FMOD::~BUFFER_FMOD()
{
    Term();
}

}

// ---------------------------------------------------------------------------
// Harness.

snd::BUFFER_FMOD *volatile g_sndBuf;

void LTCG_ROOTS_snd_buffer_fmod_gl()
{
    g_sndBuf->snd::BUFFER_FMOD::~BUFFER_FMOD();
    delete g_sndBuf;
}
