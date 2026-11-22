#ifndef TYPES_DIKCODE_H
#define TYPES_DIKCODE_H

// DirectInput key codes (dinput.h DIK_*) used by the key remap table.
enum DikCode {
    DIK_1 = 0x02, DIK_2 = 0x03, DIK_3 = 0x04, DIK_4 = 0x05, DIK_5 = 0x06,
    DIK_6 = 0x07, DIK_7 = 0x08, DIK_8 = 0x09, DIK_9 = 0x0a, DIK_0 = 0x0b,
    DIK_MINUS = 0x0c, DIK_EQUALS = 0x0d, DIK_RETURN = 0x1c, DIK_LCONTROL = 0x1d,
    DIK_APOSTROPHE = 0x28, DIK_LSHIFT = 0x2a, DIK_SLASH = 0x35, DIK_RSHIFT = 0x36,
    DIK_MULTIPLY = 0x37, DIK_LMENU = 0x38,
    DIK_NUMPAD7 = 0x47, DIK_NUMPAD8 = 0x48, DIK_NUMPAD9 = 0x49, DIK_SUBTRACT = 0x4a,
    DIK_NUMPAD4 = 0x4b, DIK_NUMPAD5 = 0x4c, DIK_NUMPAD6 = 0x4d, DIK_ADD = 0x4e,
    DIK_NUMPAD1 = 0x4f, DIK_NUMPAD2 = 0x50, DIK_NUMPAD3 = 0x51, DIK_NUMPAD0 = 0x52,
    DIK_DECIMAL = 0x53, DIK_NUMPADENTER = 0x9c, DIK_RCONTROL = 0x9d, DIK_DIVIDE = 0xb5,
    DIK_RMENU = 0xb8, DIK_HOME = 0xc7, DIK_UP = 0xc8, DIK_PRIOR = 0xc9, DIK_LEFT = 0xcb,
    DIK_RIGHT = 0xcd, DIK_END = 0xcf, DIK_DOWN = 0xd0, DIK_NEXT = 0xd1, DIK_INSERT = 0xd2,
    DIK_LWIN = 0xdb, DIK_RWIN = 0xdc
};

#endif
