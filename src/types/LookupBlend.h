#ifndef TYPES_LOOKUPBLEND_H
#define TYPES_LOOKUPBLEND_H
#include "gen/Gen_0095e780.h"

// A 16-byte blend state: a mode byte (1-3 tested by 00982380) and three floats. It sits at +0x40
// of the objects whose methods 00982380 / 009825a0 / 00982c30 call Reset (00981d80) with the
// owner. Placeholder name.
struct LookupBlend {
    unsigned char mode;                         // +0x00
    float unk_04;                               // +0x04
    float unk_08;                               // +0x08
    float unk_0c;                               // +0x0c

    LookupBlend() : mode(0), unk_04(0.0f), unk_08(0.0f), unk_0c(0.0f) {}
    // Clear this state and the owner's second slot (00981d80, placeholder name).
    void Reset(Gen_0095e780 *owner);
};

#endif
