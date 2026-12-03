#ifndef TYPES_IDIRECT3DDEVICE9_H
#define TYPES_IDIRECT3DDEVICE9_H
#include "../vpad.h"
#include "IDirect3DSurface9.h"

struct IDirect3DVertexBuffer9;

// d3d9.h IDirect3DDevice9, only the slots used so far (COM methods are __stdcall).
struct IDirect3DDevice9 {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual long __stdcall TestCooperativeLevel();                                              // slot 3
    VPAD1(a4) VPAD1(a5) VPAD1(a6) VPAD1(a7) VPAD1(a8) VPAD1(a9)
    VPAD10(b) VPAD10(c) VPAD1(d0) VPAD1(d1) VPAD1(d2) VPAD1(d3)
    virtual long __stdcall StretchRect(IDirect3DSurface9 *src, const void *srcRect, IDirect3DSurface9 *dst,
                                       const void *dstRect, int filter);                        // slot 34
    VPAD1(e0) VPAD1(e1) VPAD1(e2) VPAD1(e3) VPAD1(e4)
    virtual long __stdcall GetDepthStencilSurface(IDirect3DSurface9 **surface);                 // slot 40
    virtual long __stdcall BeginScene();                                                        // slot 41
    VPAD10(f) VPAD1(g0) VPAD1(g1) VPAD1(g2) VPAD1(g3) VPAD1(g4)
    virtual long __stdcall SetRenderState(int state, unsigned long value);                      // slot 57
    VPAD10(h) VPAD10(i) VPAD10(j) VPAD1(k0) VPAD1(k1) VPAD1(k2) VPAD1(k3) VPAD1(k4) VPAD1(k5)
    virtual long __stdcall SetVertexShaderConstantF(unsigned int start, const float *data, unsigned int count);  // slot 94
    VPAD1(l0) VPAD1(l1) VPAD1(l2) VPAD1(l3) VPAD1(l4)
    virtual long __stdcall SetStreamSource(unsigned int stream, IDirect3DVertexBuffer9 *vb,
                                           unsigned int offset, unsigned int stride);           // slot 100
    VPAD1(m0) VPAD1(m1) VPAD1(m2) VPAD1(m3) VPAD1(m4) VPAD1(m5) VPAD1(m6) VPAD1(m7)
    virtual long __stdcall SetPixelShaderConstantF(unsigned int start, const float *data, unsigned int count);   // slot 109
};

#endif
