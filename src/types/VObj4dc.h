#ifndef TYPES_VOBJ4DC_H
#define TYPES_VOBJ4DC_H
#include "AbstractObj.h"


// Virtual base AbstractObj at +0x4dc (vbptr at +0, vtordisp at +0x4d8).
struct VObj4dc : virtual AbstractObj {
    int unk_04[309];
    ~VObj4dc();
    void Tick();
};

#endif
