#ifndef TYPES_SNDINFOSOURCE_H
#define TYPES_SNDINFOSOURCE_H
#include "../vpad.h"

// The object a sound info record points to (+0x0c): hands out the FMOD sound of an entry
// (slot 9, object pushed: __stdcall). Placeholder name.
struct SndInfoSource {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4) VPAD1(a5) VPAD1(a6) VPAD1(a7) VPAD1(a8)
    virtual long __stdcall GetSound(int id, int kind, int *sound);        // slot 9
};

#endif
