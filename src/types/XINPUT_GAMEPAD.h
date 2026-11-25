#ifndef TYPES_XINPUT_GAMEPAD_H
#define TYPES_XINPUT_GAMEPAD_H

// xinput.h XINPUT_GAMEPAD (12 bytes).
struct XINPUT_GAMEPAD {
    unsigned short wButtons;                    // +0x00
    unsigned char bLeftTrigger;                 // +0x02
    unsigned char bRightTrigger;                // +0x03
    short sThumbLX;                             // +0x04
    short sThumbLY;                             // +0x06
    short sThumbRX;                             // +0x08
    short sThumbRY;                             // +0x0a
};

#endif
