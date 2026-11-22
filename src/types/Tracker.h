#ifndef TYPES_TRACKER_H
#define TYPES_TRACKER_H
#include "RegHandle.h"


// 0092fdc0
struct Tracker {
    RegHandle handle;                           // +0x00
    int id;                                     // +0x04
    int unk_08;
    int unk_0c;
    int unk_10;
    int unk_14;
    int unk_18;
    Tracker();
};

#endif
