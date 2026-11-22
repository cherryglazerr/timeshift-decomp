#ifndef TYPES_INPUTDEVICE_H
#define TYPES_INPUTDEVICE_H
#include "DikCode.h"


// 007bbf90: keyboard input with a DIK -> DIK remap table.
struct InputDevice {
    int unk_00[1194];
    int keyRemap[256];                          // +0x12a8, indexed by DIK code
    void SetupKeyRemap(unsigned int flags);
};

#endif
