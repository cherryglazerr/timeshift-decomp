// d3dDRIVER (RTTI .?AVd3dDRIVER@@), vtable 00db7a84, base vidDRIVER. Created by gen\gen.py
// (gen9, gen13); hand-written since batch15 (slot signatures, device), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members: only the fields generated getters/setters use.
#ifndef TYPES_D3DDRIVER_H
#define TYPES_D3DDRIVER_H
#include "vidDRIVER.h"
#include "IDirect3DDevice9.h"
#include "IDirect3DQuery9.h"
#include "txmTEXTURE.h"
#include "QueryPtrArray.h"

struct d3dDRIVER : vidDRIVER {
    virtual ~d3dDRIVER();                        // slot 0: 0079aea0 (deleting)
    virtual int vf01();                          // slot 1: 0079d360
    virtual void vf02();                         // slot 2: 0079ce70
    virtual void vf03();                         // slot 3: 0079cfc0
    virtual void vf05();                         // slot 5: 0079c1f0
    virtual void vf06();                         // slot 6: 0079af40
    virtual void vf07();                         // slot 7: 0079af70
    virtual void vf09();                         // slot 9: 0079b620
    virtual void vf10();                         // slot 10: 0079b9f0
    virtual void vf11();                         // slot 11: 0079bb70
    virtual void vf17();                         // slot 17: 0079b1b0
    virtual void vf18();                         // slot 18: 0079b190
    virtual void vf19();                         // slot 19: 0079bca0
    virtual void vf21();                         // slot 21: 0079bcb0
    virtual void vf22();                         // slot 22: 0079bd70
    virtual void vf23(int a0);                   // slot 23: 0079bf50
    virtual void vf24();                         // slot 24: 0079be20
    virtual void vf25();                         // slot 25: 0079c200
    virtual void vf27(int a0, int a1);           // slot 27: 0079bdc0
    virtual void vf28(int a0, int a1);           // slot 28: 0079bdf0
    virtual void vf29(int a0);                   // slot 29: 0079bc60
    virtual void vf30();                         // slot 30: 0079bc70
    virtual void vf31();                         // slot 31: 0079bc90
    virtual void vf32();                         // slot 32: 0079be00
    virtual void vf33();                         // slot 33: 0079be10
    virtual void vf34();                         // slot 34: 0079c3c0
    virtual void vf35(int x, int y, int w, int h, float minZ, float maxZ);   // slot 35: 0079c640
    virtual void vf36();                         // slot 36: 0079c8e0
    virtual int vf37(txmD3D_TEX *dst, txmD3D_TEX *src);   // slot 37: 0079c830 (StretchRect level 0)
    virtual void vf38();                         // slot 38: 0079ca90
    virtual int vf39(int a0, int a1);            // slot 39: 0079ccb0
    virtual void vf40(int a0, int a1, int a2);   // slot 40: 0079d260
    virtual void vf41();                         // slot 41: 0079d310
    virtual void vf42();                         // slot 42: 007c3540
    virtual void vf43();                         // slot 43: 007c3850
    virtual void vf44();                         // slot 44: 007c37e0
    virtual void vf45();                         // slot 45: 007c3800
    virtual void vf46();                         // slot 46: 007c3830
    virtual void vf47(int a);                    // slot 47: 007c34c0
    virtual void vf48(int a, int b);             // slot 48: 007c3500
    virtual void vf49();                         // slot 49: 0079abf0
    virtual void vf50();                         // slot 50: 007c51f0
    virtual void vf51();                         // slot 51: 007c4900
    virtual void vf52();                         // slot 52: 007c4dd0
    virtual void vf53();                         // slot 53: 007c4050
    virtual void vf54(int color, int alpha);     // slot 54: 007c3b90 (colour write mask)
    virtual void vf55(float bias, float slope);   // slot 55: 007c3c20 (depth bias render states)
    virtual void vf56(int wireframe);            // slot 56: 007c3cf0 (fill mode)
    virtual void vf57();                         // slot 57: 007c3cc0
    virtual void vf58();                         // slot 58: 007c3d60
    virtual void vf59();                         // slot 59: 007c3da0
    virtual void vf60();                         // slot 60: 007c3de0
    virtual void vf61(int write, int test, int func);   // slot 61: 007c3f10 (cached depth states)
    virtual void vf62(int stream, StreamSource *src);   // slot 62: 007c33b0 (cached SetStreamSource)
    virtual void vf63(int a0, int a1);           // slot 63: 007c3470
    virtual void vf64();                         // slot 64: 0079ac00
    virtual void vf65();                         // slot 65: 0079aff0
    virtual void vf66();                         // slot 66: 0079b050
    virtual void vf67();                         // slot 67: 007c7e50
    virtual void vf68(vidOCCLUSION_QUERY *q);    // slot 68: 007c7ee0 (remove and delete a query)
    virtual void vf69();                         // slot 69: 0079b120
    virtual void vf70();                         // slot 70: 0079b0b0
    int unk_2a0[2];                              // +0x2a0 unknown
    txmTEXTURE *depthTex;                        // +0x2a8 "__DRV_REND_D24S__" (vf02)
    int unk_2ac;                                 // +0x2ac unknown
    txmTEXTURE *depthTexLow;                     // +0x2b0 "__DRV_REND_D24S_LOWRES__" (vf02)
    int unk_2b4[301];                            // +0x2b4 unknown
    int unk_768;                                 // +0x768 (read by vf01 0079d360)
    int unk_76c[72];                             // +0x76c unknown
    IDirect3DDevice9 *device;                    // +0x88c (as ShaderRenderer::device)
    int unk_890;                                 // +0x890 unknown
    IDirect3DSurface9 *depthSurface;             // +0x894 (GetDepthStencilSurface in vf02)
    int unk_898[2];                              // +0x898 unknown
    int unk_8a0;                                 // +0x8a0 (constant from vf05 0079c1f0)
    int unk_8a4[10];                             // +0x8a4 unknown
    IDirect3DQuery9 *frameQuery;                 // +0x8cc (Issue(D3DISSUE_END) in vf21)
    int unk_8d0[392];                            // +0x8d0 unknown
    QueryPtrArray queries;                       // +0xef0 (vf67 adds, vf68 removes)
};

#endif
