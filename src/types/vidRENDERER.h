#ifndef TYPES_VIDRENDERER_H
#define TYPES_VIDRENDERER_H
#include "../vpad.h"

// The renderer at 010363ec (batch5c.cpp names the same address g_keySeek). Name
// unknown; only the slots and fields the passes use.
class vidRENDERER {
public:
    VPAD10(a) VPAD10(b) VPAD10(c) VPAD10(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)
    virtual void SetVSConsts(int start, const float *data, int count);     // slot 43 (+0xac)
    virtual void *Alloc(int size, int align);                               // slot 44 (+0xb0)
    virtual void vf45();
    virtual void vf46();                                                    // slot 46 (+0xb8)

    int unk_04[155];                            // +0x04
    int unk_270;                                // +0x270
    int unk_274;                                // +0x274
};

#endif
