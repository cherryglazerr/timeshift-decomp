#ifndef TYPES_DIPROPHEADER_H
#define TYPES_DIPROPHEADER_H
#include "WinTypes.h"

// dinput.h DIPROPHEADER (16 bytes).
struct DIPROPHEADER {
    DWORD dwSize;                               // +0x00
    DWORD dwHeaderSize;                         // +0x04
    DWORD dwObj;                                // +0x08
    DWORD dwHow;                                // +0x0c
};

#endif
