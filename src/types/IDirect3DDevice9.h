#ifndef TYPES_IDIRECT3DDEVICE9_H
#define TYPES_IDIRECT3DDEVICE9_H
#include "../vpad.h"

// d3d9.h IDirect3DDevice9, only the slots used so far (COM methods are __stdcall).
struct IDirect3DDevice9 {
    VPAD10(a) VPAD10(b) VPAD10(c) VPAD10(d) VPAD10(e) VPAD10(f) VPAD10(g) VPAD10(h) VPAD10(i)
    VPAD1(j0) VPAD1(j1) VPAD1(j2) VPAD1(j3)
    virtual long __stdcall SetVertexShaderConstantF(unsigned int start, const float *data, unsigned int count);  // slot 94
    VPAD10(k) VPAD1(l0) VPAD1(l1) VPAD1(l2) VPAD1(l3)
    virtual long __stdcall SetPixelShaderConstantF(unsigned int start, const float *data, unsigned int count);   // slot 109
};

#endif
