#ifndef TYPES_IDIRECT3DVERTEXBUFFER9_H
#define TYPES_IDIRECT3DVERTEXBUFFER9_H
#include "../vpad.h"

// d3d9.h IDirect3DVertexBuffer9, only the slots used so far (COM methods are __stdcall).
// Slots 3-10 IDirect3DResource9.
enum {
    D3DLOCK_NOOVERWRITE = 0x1000,
    D3DLOCK_DISCARD = 0x2000
};

struct IDirect3DVertexBuffer9 {
    virtual long __stdcall QueryInterface(const void *iid, void **out);   // slot 0
    virtual unsigned long __stdcall AddRef();                             // slot 1
    virtual unsigned long __stdcall Release();                            // slot 2
    VPAD1(a3) VPAD1(a4) VPAD1(a5) VPAD1(a6) VPAD1(a7) VPAD1(a8) VPAD1(a9) VPAD1(a10)
    virtual long __stdcall Lock(unsigned int offset, unsigned int size, void **data, unsigned long flags);  // slot 11
    virtual long __stdcall Unlock();                                      // slot 12
};

#endif
