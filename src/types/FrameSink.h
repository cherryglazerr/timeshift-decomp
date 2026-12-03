#ifndef TYPES_FRAMESINK_H
#define TYPES_FRAMESINK_H
#include "../vpad.h"

// The object at 01096180, told at the end of each frame (vidDRIVER::vf22). Placeholder name;
// class unknown, only the slot used.
struct FrameSink {
    VPAD10(a) VPAD1(b0)
    virtual void vf11();                        // slot 11
};

#endif
