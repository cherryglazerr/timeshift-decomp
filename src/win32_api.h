// Win32 / winsock functions the game imports (no Platform SDK headers in this build).
#ifndef WIN32_API_H
#define WIN32_API_H
#include "types/WinTypes.h"
#include "types/LARGE_INTEGER.h"
#include "types/CRITICAL_SECTION.h"
#include "types/sockaddr.h"
#include "types/fd_set.h"
#include "types/timeval.h"
#include "types/RECT.h"

struct IDirect3DSurface9;

// kernel32 / winmm (called through the import table)
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER *count);  // 0xd11310
extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime(void);                            // 0xd11544
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" __declspec(dllimport) DWORD __stdcall GetCurrentThreadId(void);                     // 0xd11154
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *cs);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *cs);
extern "C" __declspec(dllimport) LONG __stdcall InterlockedIncrement(volatile LONG *p);
extern "C" __declspec(dllimport) LONG __stdcall InterlockedDecrement(volatile LONG *p);
extern "C" __declspec(dllimport) HMODULE __stdcall LoadLibraryW(const wchar_t *name);           // 0xd1131c
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE h, const char *name);  // 0xd11304
extern "C" __declspec(dllimport) long __stdcall SendMessageA(HWND h, unsigned int msg, unsigned int w, long l);  // 0xd114b0
extern "C" __declspec(dllimport) int __stdcall SetRect(RECT *r, int left, int top, int right, int bottom);  // 0xd114e4

// ws2_32, called through the linker's jump thunks (call rel32, so no dllimport):
// 00a95e74 closesocket, 00a95e98 recvfrom, 00a95ebc select, 00a95eb0 __WSAFDIsSet,
// 00a95e56 htonl (ordinal 8), 00a95e5c ntohl (ordinal 14)
extern "C" int __stdcall closesocket(int s);
extern "C" int __stdcall recvfrom(int s, char *buf, int len, int flags, sockaddr *from, int *fromlen);
extern "C" int __stdcall select(int n, fd_set *r, fd_set *w, fd_set *e, const timeval *t);
extern "C" int __stdcall __WSAFDIsSet(unsigned int s, fd_set *set);
extern "C" unsigned long __stdcall htonl(unsigned long v);
extern "C" unsigned long __stdcall ntohl(unsigned long v);

// d3dx9_34, called through the linker's jump thunk (call rel32): 00bf83ea
extern "C" long __stdcall D3DXLoadSurfaceFromMemory(IDirect3DSurface9 *dst, const void *dstPalette,
                                                    const RECT *dstRect, const void *src, int srcFormat,
                                                    unsigned int srcPitch, const void *srcPalette,
                                                    const RECT *srcRect, unsigned long filter,
                                                    unsigned long colorKey);

#endif
