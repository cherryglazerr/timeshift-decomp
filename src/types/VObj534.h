#ifndef TYPES_VOBJ534_H
#define TYPES_VOBJ534_H
#include "AbstractObj.h"


// Virtual base AbstractObj at +0x534 (vbptr at +0, vtordisp at +0x530).
struct VObj534 : virtual AbstractObj {
    int unk_04[331];
    ~VObj534();
    void Tick();
};

#endif
