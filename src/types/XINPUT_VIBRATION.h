#ifndef TYPES_XINPUT_VIBRATION_H
#define TYPES_XINPUT_VIBRATION_H

// xinput.h XINPUT_VIBRATION (4 bytes).
struct XINPUT_VIBRATION {
    unsigned short wLeftMotorSpeed;             // +0x00
    unsigned short wRightMotorSpeed;            // +0x02
};

#endif
