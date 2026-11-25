#ifndef TYPES_DIPROPDWORD_H
#define TYPES_DIPROPDWORD_H
#include "DIPROPHEADER.h"

// dinput.h DIPROPDWORD (20 bytes).
struct DIPROPDWORD {
    DIPROPHEADER diph;                          // +0x00
    DWORD dwData;                               // +0x10
};

#endif
