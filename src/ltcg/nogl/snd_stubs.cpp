// Link stubs for src/ltcg/snd_buffer_fmod_gl.cpp, compiled WITHOUT /GL (listed in
// src/ltcg/nogl.txt). Not part of any comparison. The globals live here so that LTCG
// cannot fold their values.
#include "../../types/snd_BUFFER_FMOD.h"
#include "../../types/snd_SYSTEM.h"
#include "../../types/snd_BANK.h"
#include "../../types/snd_FMOD_INFO.h"
#include "../../types/snd_FMOD_VECTOR.h"
#include "../../types/WinTypes.h"

snd::SYSTEM *g_sndSystem;                       // 0107f8b8
DWORD g_sndThread;                              // 0107f8e4
snd_BANK *g_sndBank;                            // 0107f8e8

void SndWarning(const char *fmt, ...) { g_sndThread = fmt[0]; }          // 007e9710
void snd::BUFFER_FMOD::Prepare() { channel = 1; }                        // 00776c50
void snd::BUFFER_FMOD::Advance(float dt) { panLevel = dt; }              // 00776cd0

extern "C" int __stdcall fmod_00a4c730(int channel, int a, int b, snd_FMOD_INFO *info) { info->time = a + b; return channel; }
extern "C" int __stdcall fmod_00a4c880(int sound, int what, unsigned int *value, int d) { *value = what + d; return sound; }
extern "C" int __stdcall fmod_00a4c760(int channel) { return channel; }
extern "C" int __stdcall fmod_00a4c790(int channel, int a) { return channel + a; }
extern "C" int __stdcall fmod_00a4c9a0(int channel, float volume) { return channel + (int)volume; }
extern "C" int __stdcall fmod_00a4c9d0(int channel, float *volume) { *volume = 1.0f; return channel; }
extern "C" int __stdcall fmod_00a4ca30(int channel, float *pitch) { *pitch = 1.0f; return channel; }
extern "C" int __stdcall fmod_00a4ca60(int channel, bool pause) { return channel + pause; }
extern "C" int __stdcall fmod_00a53140(int stream) { return stream; }
extern "C" int __stdcall fmod_00a4c7c0(int channel, const char *name, int *handle) { *handle = channel + name[0]; return 0; }
extern "C" int __stdcall fmod_00a4ca00(int channel, float pitch) { return channel + (int)pitch; }
extern "C" int __stdcall fmod_00a4cbc0(int channel, float *direct, float *reverb) { *direct = *reverb; return channel; }
extern "C" int __stdcall fmod_00a52fc0(int handle, float level) { return handle + (int)level; }
extern "C" int __stdcall fmod_00a4cb20(int channel, const snd_FMOD_VECTOR *pos, const snd_FMOD_VECTOR *vel, int a) { return channel + (int)pos->x + (int)vel->y + a; }
extern "C" int __stdcall fmod_00a4cb50(int channel, snd_FMOD_VECTOR *pos, snd_FMOD_VECTOR *vel, int a) { pos->x = vel->y; return channel + a; }
extern "C" int __stdcall fmod_00a4cb80(int channel, float direct, float reverb) { return channel + (int)(direct + reverb); }
float Vec3::Length() const { return x + y + z; }                        // 00403ad0
