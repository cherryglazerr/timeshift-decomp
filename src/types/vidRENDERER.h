#ifndef TYPES_VIDRENDERER_H
#define TYPES_VIDRENDERER_H
#include "../vpad.h"
#include "txmTEXTURE.h"
#include "vidBIND_MODE.h"
#include "vidBIND_STACK.h"
#include "VtxEntry.h"

// The renderer at 010363ec (batch5c.cpp SeekKeyFrame tests it). Name
// unknown; only the slots and fields the passes use.
class vidRENDERER {
public:
    VPAD10(a) VPAD10(b) VPAD10(c) VPAD1(d0) VPAD1(d1) VPAD1(d2) VPAD1(d3)
    virtual int vf34(int stage, txmTEXTURE *tex, vidBIND_MODE mode);          // slot 34 (+0x88; d3dDRIVER::vf02;
                                                // returns a value: PopBinding 00770050 passes it on)
    VPAD1(d5) VPAD1(d6) VPAD1(d7) VPAD1(d8) VPAD1(d9) VPAD1(e0) VPAD1(e1) VPAD1(e2)
    virtual void SetVSConsts(int start, const float *data, int count);     // slot 43 (+0xac)
    virtual void *Alloc(int size, int align);                               // slot 44 (+0xb0)
    virtual void vf45();
    virtual void vf46();                                                    // slot 46 (+0xb8)
    virtual void vf47(int a);                                               // slot 47 (+0xbc; vidDRIVER::vf11)
    virtual void vf48(int a, int b);                                        // slot 48 (+0xc0; vidDRIVER::vf11)
    VPAD1(f2) VPAD1(f3) VPAD1(f4) VPAD1(f5) VPAD1(f6) VPAD1(f7) VPAD1(f8) VPAD1(f9)
    VPAD1(g0) VPAD1(g1) VPAD1(g2) VPAD1(g3) VPAD1(g4)
    virtual void vf62(int stage, int a);                                    // slot 62 (+0xf8; vidDRIVER::vf22 clears 16 stages)
    virtual void vf63(int a, int b);                                        // slot 63 (+0xfc; vidDRIVER::vf11)

    int unk_04[66];                             // +0x04
    VtxEntry *curEntry;                         // +0x10c (as vidDRIVER; 00670700 reads its size)
    int unk_110[4];                             // +0x110
    vidBIND_STACK binds;                        // +0x120 (popped by 00770050)
    int unk_128[82];                            // +0x128
    int unk_270;                                // +0x270
    int unk_274;                                // +0x274
    unsigned int caps;                          // +0x278 (bit 0x200: low-res depth texture without format, d3dDRIVER::vf02)
};

#endif
