#ifndef TYPES_SCRATCHPROVIDER_H
#define TYPES_SCRATCHPROVIDER_H
#include "../vpad.h"

// The object at g_odqScratch (00ecbdb0): slot 16 returns a scratch vertex buffer that the
// vidODQ_* queries fill and return (007acef0, 007acff0). Other slots unknown.
struct ScratchProvider {
    VPAD10(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4) VPAD1(b5)
    virtual void *GetBuffer();                  // slot 16 (+0x40)
};

#endif
