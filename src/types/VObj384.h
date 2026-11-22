#ifndef TYPES_VOBJ384_H
#define TYPES_VOBJ384_H
#include "AbstractObj.h"


// Virtual base AbstractObj at +0x384 (vbptr at +0, vtordisp at +0x380).
struct VObj384 : virtual AbstractObj {
    int unk_04[223];
    ~VObj384();
    void Tick();
};

#endif
