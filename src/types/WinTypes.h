#ifndef TYPES_WINTYPES_H
#define TYPES_WINTYPES_H

// Win32 base typedefs (no Platform SDK headers in this build).
typedef unsigned long DWORD;
typedef long LONG;
typedef struct HWND__ *HWND;
typedef struct HINSTANCE__ *HMODULE;
typedef int (__stdcall *FARPROC)();

#endif
