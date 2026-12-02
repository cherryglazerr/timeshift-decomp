#ifndef TYPES_IDIRECT3DTEXTURE9_H
#define TYPES_IDIRECT3DTEXTURE9_H
#include "../vpad.h"
#include "IDirect3DSurface9.h"

// d3d9.h IDirect3DTexture9, only the slots used so far (COM methods are __stdcall).
// Slots 3-10 IDirect3DResource9, 11-16 IDirect3DBaseTexture9.
struct IDirect3DTexture9 {
    virtual long __stdcall QueryInterface(const void *iid, void **out);   // slot 0
    virtual unsigned long __stdcall AddRef();                             // slot 1
    virtual unsigned long __stdcall Release();                            // slot 2
    VPAD10(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4)
    virtual long __stdcall GetSurfaceLevel(unsigned int level, IDirect3DSurface9 **out);   // slot 18
};

#endif
