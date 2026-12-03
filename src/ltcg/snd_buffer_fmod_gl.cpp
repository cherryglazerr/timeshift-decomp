// snd::BUFFER_FMOD (vtable 00db782c). Built with LTCG: the class's module is /GL (the
// constructor 00787c90 takes this in esi), and the plain build reuses the flags word and
// the constant 1 differently from the game. Every method first checks the calling thread
// (SND_CHECK_THREAD). The FMOD entry points are the game's FMOD build (middleware),
// named by address; stand-ins in nogl/snd_stubs.cpp.
// @flags /O2 /Ob1 /Oy /GS /Gy /arch:SSE /fp:fast
#include "../types/snd_BUFFER_FMOD.h"
#include "../types/snd_SYSTEM.h"
#include "../types/snd_BANK.h"
#include "../types/snd_FMOD_INFO.h"
#include "../types/snd_FMOD_VECTOR.h"
#include "../types/snd_SYSTEM_FMOD.h"
#include "../types/snd_INFO_ITERATOR_IMPL.h"
#include "../win32_api.h"

extern snd::SYSTEM *g_sndSystem;                // 0107f8b8
extern DWORD g_sndThread;                       // 0107f8e4
extern snd_BANK *g_sndBank;                     // 0107f8e8
extern Vec3 g_baseDir;                          // 01095f64

void SndWarning(const char *fmt, ...);          // 007e9710

extern "C" int __stdcall fmod_00a4c730(int channel, int a, int b, snd_FMOD_INFO *info);
extern "C" int __stdcall fmod_00a4c880(int sound, int what, unsigned int *value, int d);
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
extern "C" int __stdcall fmod_00a4cb20(int channel, const snd_FMOD_VECTOR *pos, const snd_FMOD_VECTOR *vel, int a);
extern "C" int __stdcall fmod_00a4cb50(int channel, snd_FMOD_VECTOR *pos, snd_FMOD_VECTOR *vel, int a);
extern "C" int __stdcall fmod_00a4cb80(int channel, float direct, float reverb);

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

// @match 00635a00 90 ?IsFinite@Vec3@@ Vec3::IsFinite
int Vec3::IsFinite() const
{
    if (!::IsFinite(x))
        return 0;
    if (!::IsFinite(y))
        return 0;
    return ::IsFinite(z);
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

// @match 007bebf0 203 ?SetOcclusion@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::SetOcclusion
void BUFFER_FMOD::SetOcclusion(float direct, float reverb)
{
    SND_CHECK_THREAD(;)
    if (!IsCreated() || !IsFinite(direct) || !IsFinite(reverb))
        return;
    if (IsBit14())
        reverb = 1.0f;
    if (fmod_00a4cb80(channel, direct, reverb))
        Stop(1);
}

// @match 007be8c0 283 ?GetPosVel@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::GetPosVel
void BUFFER_FMOD::GetPosVel(Vec3 *outPos, Vec3 *outVel)
{
    SND_CHECK_THREAD(;)
    snd_FMOD_VECTOR p = {};
    snd_FMOD_VECTOR v = {};
    if (IsCreated() && IsBit4() && fmod_00a4cb50(channel, &p, &v, 0) == 0) {
        if (outPos) {
            outPos->x = p.x;
            outPos->y = p.y;
            outPos->z = p.z;
        }
        if (outVel) {
            outVel->x = v.x;
            outVel->y = v.y;
            outVel->z = v.z;
        }
        return;
    }
    if (outPos)
        *outPos = pos;
    if (outVel)
        *outVel = vel;
}

// @match 007be6b0 192 ?UpdatePosVel@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::UpdatePosVel
void BUFFER_FMOD::UpdatePosVel(int chan)
{
    SND_CHECK_THREAD(;)
    snd_FMOD_VECTOR p;
    snd_FMOD_VECTOR v;
    p.x = pos.x;
    p.y = pos.y;
    p.z = pos.z;
    v.x = vel.x;
    v.y = vel.y;
    v.z = vel.z;
    int r = fmod_00a4cb20(chan, &p, &v, 0);
    if (r != 11 && !IsBit5() && r != 0)
        Stop(1);
}

// @match 007be770 323 ?SetPosVel@BUFFER_FMOD@snd@@ snd::BUFFER_FMOD::SetPosVel
void BUFFER_FMOD::SetPosVel(const Vec3 *p, const Vec3 *v)
{
    SND_CHECK_THREAD(;)
    pos = *p;
    vel = *v;
    if (IsCreated() && !IsInactive() && IsBit1() && IsBit4() && pos.IsFinite() && vel.IsFinite()) {
        if (vel.LengthSq() > 7225.0f)
            vel = *v * (85.0f / vel.Length());
        UpdatePosVel(channel);
    }
}

// ---------------------------------------------------------------------------
// Stand-ins for the slots not reconstructed (not compared); the LTCG link needs the
// whole vtable.

void BUFFER_FMOD::Stop(int) {}

// @match 00787d50 28 ??_GBUFFER_FMOD@snd@@ snd::BUFFER_FMOD::`scalar deleting destructor'
// @match 00787cf0 95 ??1BUFFER_FMOD@snd@@UAE@XZ snd::BUFFER_FMOD::~BUFFER_FMOD
BUFFER_FMOD::~BUFFER_FMOD()
{
    Term();
}

}

// ---------------------------------------------------------------------------
// snd::SYSTEM_FMOD (batch16): the listener. Same module as BUFFER_FMOD (thread check, warning).

namespace snd {

// @match 0078c0e0 327 ?SetListener@SYSTEM_FMOD@snd@@ snd::SYSTEM_FMOD::SetListener
void SYSTEM_FMOD::SetListener(Vec3 pos, Vec3 vel, Vec3 fwd, Vec3 up)
{
    if (!(flags & 1))
        return;
    SND_CHECK_THREAD(;)
    listenerPos = pos;
    if (!pos.IsFinite() || !up.IsFinite())
        return;
    snd_FMOD_VECTOR p, v, f, u;
    p.x = pos.x;
    p.y = pos.y;
    p.z = pos.z;
    v.x = g_baseDir.x;
    v.y = g_baseDir.y;
    v.z = g_baseDir.z;
    f.x = fwd.x;
    f.y = fwd.y;
    f.z = fwd.z;
    u.x = up.x;
    u.y = up.y;
    u.z = up.z;
    fmod->set3DListenerAttributes(0, &p, &v, &f, &u);
}

// @match 0078c230 282 ?GetListener@SYSTEM_FMOD@snd@@ snd::SYSTEM_FMOD::GetListener
void SYSTEM_FMOD::GetListener(snd_FMOD_VECTOR *pos, snd_FMOD_VECTOR *vel, snd_FMOD_VECTOR *fwd, snd_FMOD_VECTOR *up)
{
    if (!(flags & 1))
        return;
    SND_CHECK_THREAD(;)
    snd_FMOD_VECTOR p, v, f, u;
    fmod->get3DListenerAttributes(0, &p, &v, &f, &u);
    if (pos) {
        pos->x = p.x;
        pos->y = p.y;
        pos->z = p.z;
    }
    if (vel) {
        vel->x = v.x;
        vel->y = v.y;
        vel->z = v.z;
    }
    if (fwd) {
        fwd->x = f.x;
        fwd->y = f.y;
        fwd->z = f.z;
    }
    if (up) {
        up->x = u.x;
        up->y = u.y;
        up->z = u.z;
    }
}

}

// ---------------------------------------------------------------------------
// snd::INFO_ITERATOR_IMPL slot 2 (batch16): length and 3D flag of the current record's sound.

namespace snd {

// @match 0078c610 253 ?GetInfo@INFO_ITERATOR_IMPL@snd@@ snd::INFO_ITERATOR_IMPL::GetInfo
bool INFO_ITERATOR_IMPL::GetInfo(SndInfo *out)
{
    if (!(g_sndSystem->flags & 1))
        return false;
    SND_CHECK_THREAD(false)
    SndInfoEntry *e = &list->data[index];
    int sound = 0;
    if (e->source->GetSound(e->id, 4, &sound) != 0)
        return false;
    snd_FMOD_INFO info;
    fmod_00a4c730(sound, 0, 0, &info);
    if (e->kind != 1)
        out->length = info.time;
    else
        out->length = e->length;
    unsigned int mode = 0;
    if (fmod_00a4c880(sound, 8, &mode, 0) == 0)
        out->is3D = (mode >> 4) & 1;
    else
        out->is3D = true;
    out->unk_08 = info.unk_0c[2];
    return true;
}

}

// ---------------------------------------------------------------------------
// Harness.

snd::BUFFER_FMOD *volatile g_sndBuf;
snd::SYSTEM_FMOD *volatile g_sndSysFmod;
snd_FMOD_VECTOR *volatile g_sndVec;
snd::INFO_ITERATOR_IMPL *volatile g_sndInfoIt;
SndInfo *volatile g_sndInfo;
Vec3 *volatile g_sndVec3;

void LTCG_ROOTS_snd_buffer_fmod_gl()
{
    g_sndBuf->snd::BUFFER_FMOD::~BUFFER_FMOD();
    g_sndBuf->UpdatePosVel(g_sndBuf->channel);
    delete g_sndBuf;
    g_sndSysFmod->snd::SYSTEM_FMOD::SetListener(*g_sndVec3, *g_sndVec3, *g_sndVec3, *g_sndVec3);
    g_sndSysFmod->snd::SYSTEM_FMOD::GetListener(g_sndVec, g_sndVec, g_sndVec, g_sndVec);
    g_sndInfoIt->snd::INFO_ITERATOR_IMPL::GetInfo(g_sndInfo);
}
