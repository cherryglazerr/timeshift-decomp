#ifndef TYPES_IDIRECT3DQUERY9_H
#define TYPES_IDIRECT3DQUERY9_H
#include "../vpad.h"
#include "WinTypes.h"

// d3d9.h IDirect3DQuery9, only the slots used so far (COM methods are __stdcall).
enum {
    D3DISSUE_END = 1 << 0,
    D3DISSUE_BEGIN = 1 << 1
};

struct IDirect3DQuery9 {
    VPAD1(a0) VPAD1(a1)
    virtual unsigned long __stdcall Release();  // slot 2
    VPAD1(a3) VPAD1(a4) VPAD1(a5)
    virtual long __stdcall Issue(DWORD flags);  // slot 6
    virtual long __stdcall GetData(void *data, DWORD size, DWORD flags);  // slot 7
};

#endif
