#ifndef TYPES_VIDTEXTURE_MGR_H
#define TYPES_VIDTEXTURE_MGR_H
#include "../vpad.h"
#include "vidTEXTURE.h"
#include "txmTEXTURE.h"

// The texture binder at 01033a7c (batch5b.cpp Listener::Detach tests it).
// Name unknown.
class vidTEXTURE_MGR {
public:
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3)
    virtual void Bind(vidTEXTURE *tex, int stage, int flags);               // slot 4 (+0x10)
    virtual void vf05();                                                    // slot 5 (+0x14; called at the end of a frame)

    int unk_04[106];                            // +0x04
    vidTEXTURE *defaultTex;                     // +0x1ac
    vidTEXTURE *defaultTex2;                    // +0x1b0

    txmTEXTURE *Find(const char *name, unsigned int flags, int create);     // 00765870 (placeholder name)
    static void __stdcall Release(txmTEXTURE *tex);                         // 00765b60 (placeholder name)
};

#endif
