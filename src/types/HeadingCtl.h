#ifndef TYPES_HEADINGCTL_H
#define TYPES_HEADINGCTL_H
#include "HeadingTarget.h"


// 00572e40
struct HeadingCtl {
    int unk_00[5];
    HeadingTarget *target;                      // +0x14
    void SetHeading(float h);
};

#endif
