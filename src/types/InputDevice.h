#ifndef TYPES_INPUTDEVICE_H
#define TYPES_INPUTDEVICE_H
#include "DikCode.h"
#include "inpINPUT.h"
#include "IDirectInput8A.h"
#include "DIDEVICEOBJECTDATA.h"

// _inpINPUT (RTTI .?AV_inpINPUT@@, base inpINPUT), vtable 00db7034: the PC input
// implementation (DirectInput keyboard/mouse/joystick, XInput). Named InputDevice until
// the type is renamed (007bbf90's record uses this name). Only the slots reconstructed
// so far are declared.
struct InputDevice : public inpINPUT {
    virtual void vf03(int acquire);             // 00786650: Acquire (1) / Unacquire (0) all devices
    virtual int vf04(int window, int exclusive);    // 00786590: cooperative levels for window
    virtual void vf07(float a, int b);          // 007bd400
    virtual void vf08(float deadzone);          // 007bcbb0: clamp to 0..1, DIPROP_DEADZONE * 10000
    virtual int vf15(int enable);               // 007bc860: rumble on/off (gamepad found)
    virtual void vf24();                        // 007bc140: poll the keyboard into keys[]
    virtual int vf22();                         // 007bbed0: create the keyboard device
    virtual int vf27();                         // 007bcf70: create the mouse device
    virtual int vf33();                         // 007bc630: load XInput, look for a gamepad

    int unk_08[2];                              // +0x08
    float keys[256];                            // +0x10: 1.0f while the DIK key is down
    int unk_410[44];                            // +0x410
    float unk_4c0[6];                           // +0x4c0: cleared by vf07
    int unk_4d8[419];                           // +0x4d8
    float unk_b64[6];                           // +0xb64: cleared by vf07
    int unk_b7c[34];                            // +0xb7c
    int state[340];                             // +0xc04: cleared by vf03
    int unk_1154[85];                           // +0x1154
    int keyRemap[256];                          // +0x12a8, indexed by DIK code
    int unk_16a8[87];                           // +0x16a8
    IDirectInput8A *dinput;                     // +0x1804
    HWND window;                                // +0x1808: set by vf04
    IDirectInputDevice8A *keyboard;             // +0x180c
    DIDEVICEOBJECTDATA events[30];              // +0x1810: buffered keyboard events (vf24)
    unsigned char keyState[256];                // +0x1a68: GetDeviceState buffer
    IDirectInputDevice8A *mouse;                // +0x1b68
    int unk_1b6c[2];                            // +0x1b6c
    float unk_1b74;                             // +0x1b74: vf07 sets 2a - 1 (a clamped to 0..1)
    float unk_1b78;                             // +0x1b78: the same
    float unk_1b7c;                             // +0x1b7c: vf07 clears it
    int unk_1b80[15];                           // +0x1b80
    IDirectInputDevice8A *joystick;             // +0x1bbc
    int unk_1bc0[1378];                         // +0x1bc0
    float deadzone;                             // +0x3148: set by vf08 (0..1)
    int hasGamepad;                             // +0x314c: XInput gamepad 0 found (vf33)
    int unk_3150[30];                           // +0x3150
    int rumble;                                 // +0x31c8: set by vf15
    HMODULE xinput;                             // +0x31cc: xinput9_1_0.dll
    FARPROC xinputSetState;                     // +0x31d0
    void SetupKeyRemap(unsigned int flags);     // 007bbf90
};

#endif
