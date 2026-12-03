#ifndef TYPES_LOOKUPUSER_H
#define TYPES_LOOKUPUSER_H
#include "LookupTable.h"
#include "../vpad.h"


// 0096f740. Polymorphic: IsActive is slot 10 of the vtable at 00dbef10, so this is the class the
// generator calls Gen_00dbef10 (batch16; the two placeholder names are not merged yet).
struct LookupUser {
    VPAD10(a)                                   // slots 0-9
    virtual int IsActive();                     // slot 10: 0096f740
    LookupTable *table;                         // +0x04
    int enabled;                                // +0x08
    int unk_0c;
    float time;                                 // +0x10 (position in the looked-up sound/animation)
    int unk_14[2];
    int key;                                    // +0x1c
    unsigned int flags;                         // +0x20 (bit 5: no fade-out)
    float fadeIn;                               // +0x24 (fade-in length)
    float GetFade();                            // 0096ff40 (placeholder name)
    bool IsBit5() const { return (flags >> 5) & 1; }
};

#endif
