#ifndef TYPES_TXMD3D_TEX_H
#define TYPES_TXMD3D_TEX_H
#include "txmTEXTURE.h"
#include "IDirect3DTexture9.h"

// txmD3D_TEX (RTTI .?AVtxmD3D_TEX@@), vtable 00dba9d4, base txmTEXTURE: the Direct3D texture.
// Its own slots are not declared yet; members only as far as used.
enum {
    D3DPTEXTURECAPS_POW2 = 0x2,
    D3DPTEXTURECAPS_SQUAREONLY = 0x20,
    D3DPTEXTURECAPS_NONPOW2CONDITIONAL = 0x100
};

class txmD3D_TEX : public txmTEXTURE {
public:
    virtual int vf14(int level, int color);     // slot 14: 007c6de0 (fill a level with one colour; color points to 4 bytes)
    virtual int vf17(int *w, int *h);           // slot 17: 007c5dc0 (fit a size to the device caps)
    int unk_38[2];                              // +0x38 unknown
    IDirect3DTexture9 *tex;                     // +0x40 (d3dDRIVER::vf37 takes its level 0)
};

#endif
