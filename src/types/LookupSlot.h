#ifndef TYPES_LOOKUPSLOT_H
#define TYPES_LOOKUPSLOT_H
#include "LookupInfo.h"
#include "Vec4.h"

// The module's own 1.0f constant (a named const, not the shared __real@3f800000 at 00d70cfc).
static const float g_one = 1.0f;               // 00d1d5d4

// A looked-up entry with its key and four floats (24 bytes; Gen_0095e780 +0x10, +0x28).
// Placeholder name.
struct LookupSlot {
    LookupInfo *info;                           // +0x00
    int key;                                    // +0x04 (-1 when empty)
    Vec4 v;                                     // +0x08

    LookupSlot() : info(0), key(-1), v(0.0f, 0.0f, 0.0f, g_one) {}
    void Reset() { *this = LookupSlot(); }
};

#endif
