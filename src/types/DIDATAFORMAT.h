#ifndef TYPES_DIDATAFORMAT_H
#define TYPES_DIDATAFORMAT_H
#include "WinTypes.h"

// dinput.h DIDATAFORMAT (24 bytes); the game uses dinput8.lib's c_dfDIMouse etc.
struct DIDATAFORMAT {
    DWORD dwSize;                               // +0x00
    DWORD dwObjSize;                            // +0x04
    DWORD dwFlags;                              // +0x08
    DWORD dwDataSize;                           // +0x0c
    DWORD dwNumObjs;                            // +0x10
    void *rgodf;                                // +0x14
};

#endif
