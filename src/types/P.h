#ifndef TYPES_P_H
#define TYPES_P_H
#include "Q.h"


struct P {
    int unk_00;                                 // +0x00 (cleared by L::ReleaseData)
    int unk_04;                                 // +0x04 (set to -1 by L::ReleaseData)
    int unk_08[36];
    Q *q;                                       // +0x98
    void Reset()
    {
        unk_00 = 0;
        unk_04 = -1;
    }
};

#endif
