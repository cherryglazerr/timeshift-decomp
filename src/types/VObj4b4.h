#ifndef TYPES_VOBJ4B4_H
#define TYPES_VOBJ4B4_H
#include "AbstractObj.h"


// Virtual base AbstractObj at +0x4b4 (vbptr at +0, vtordisp at +0x4b0).
struct VObj4b4 : virtual AbstractObj {
    int unk_04[299];
    ~VObj4b4();
    void Tick();
};

#endif
