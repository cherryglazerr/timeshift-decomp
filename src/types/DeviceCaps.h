#ifndef TYPES_DEVICECAPS_H
#define TYPES_DEVICECAPS_H

// 007aca20 (this in edx): capability bits translated from a 64-bit caps word.
struct DeviceCaps {
    int unk_00[4];
    unsigned int flags;                         // +0x10
    void SetFromCaps(unsigned __int64 caps);
};

#endif
