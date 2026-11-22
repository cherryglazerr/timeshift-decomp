#ifndef TYPES_VOBJ4C4_H
#define TYPES_VOBJ4C4_H
#include "AbstractObj.h"


// Virtual base AbstractObj at +0x4c4 (vbptr at +0, vtordisp at +0x4c0).
struct VObj4c4 : virtual AbstractObj {
    int unk_04[303];
    ~VObj4c4();
    void Tick();
};

#endif
