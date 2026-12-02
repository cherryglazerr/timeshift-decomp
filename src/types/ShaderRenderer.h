#ifndef TYPES_SHADERRENDERER_H
#define TYPES_SHADERRENDERER_H
#include "IDirect3DDevice9.h"
#include "DirtyBits.h"

// The renderer at g_renderer (0107f838): shader constant shadows and their dirty
// registers (007c3970).
struct ShaderRenderer {
    int unk_00[451];                            // +0x00 unknown
    int unk_70c[15];                            // +0x70c D3DCAPS9 from DeviceType to ShadeCaps
    unsigned int textureCaps;                   // +0x748 D3DCAPS9::TextureCaps
    int unk_74c[6];                             // +0x74c D3DCAPS9 TextureFilterCaps..LineCaps
    unsigned int maxTextureWidth;               // +0x764 D3DCAPS9::MaxTextureWidth
    unsigned int maxTextureHeight;              // +0x768 D3DCAPS9::MaxTextureHeight
    int unk_76c[72];                            // +0x76c unknown
    IDirect3DDevice9 *device;                   // +0x88c
    int unk_890[80];
    float (*vsConsts)[4];                       // +0x9d0
    float (*psConsts)[4];                       // +0x9d4
    DirtyBits<257> vsDirty;                     // +0x9d8
    DirtyBits<65> psDirty;                      // +0xddc
    int vsDirtyMin;                             // +0xee0
    int vsDirtyMax;                             // +0xee4
    int psDirtyMin;                             // +0xee8
    int psDirtyMax;                             // +0xeec
};

#endif
