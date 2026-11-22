#ifndef TYPES_SHADERRENDERER_H
#define TYPES_SHADERRENDERER_H
#include "IDirect3DDevice9.h"
#include "DirtyBits.h"

// The renderer at g_renderer (0107f838): shader constant shadows and their dirty
// registers (007c3970).
struct ShaderRenderer {
    int unk_00[547];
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
