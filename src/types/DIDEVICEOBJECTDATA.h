#ifndef TYPES_DIDEVICEOBJECTDATA_H
#define TYPES_DIDEVICEOBJECTDATA_H
#include "WinTypes.h"

// dinput.h DIDEVICEOBJECTDATA (20 bytes): one buffered input event.
struct DIDEVICEOBJECTDATA {
    DWORD dwOfs;                                // +0x00: the DIK code for a keyboard
    DWORD dwData;                               // +0x04: bit 7 = pressed
    DWORD dwTimeStamp;                          // +0x08
    DWORD dwSequence;                           // +0x0c
    DWORD uAppData;                             // +0x10
};

#endif
