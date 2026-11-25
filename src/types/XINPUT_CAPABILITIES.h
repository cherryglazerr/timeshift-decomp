#ifndef TYPES_XINPUT_CAPABILITIES_H
#define TYPES_XINPUT_CAPABILITIES_H
#include "XINPUT_GAMEPAD.h"
#include "XINPUT_VIBRATION.h"

// xinput.h XINPUT_CAPABILITIES (20 bytes).
struct XINPUT_CAPABILITIES {
    unsigned char Type;                         // +0x00: 1 = XINPUT_DEVTYPE_GAMEPAD
    unsigned char SubType;                      // +0x01: 1 = XINPUT_DEVSUBTYPE_GAMEPAD
    unsigned short Flags;                       // +0x02
    XINPUT_GAMEPAD Gamepad;                     // +0x04
    XINPUT_VIBRATION Vibration;                 // +0x10
};

#endif
