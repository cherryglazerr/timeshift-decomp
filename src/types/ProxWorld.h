#ifndef TYPES_PROXWORLD_H
#define TYPES_PROXWORLD_H
#include "ProxEntry.h"

// The object at Gen_00dad958 +0x98 that owns the ProxEntry array. Placeholder name;
// members only as far as used.
struct ProxWorld {
    int unk_00[2743];                           // +0x00 unknown
    ProxEntry *entries;                         // +0x2adc
    int unk_2ae0[2];                            // +0x2ae0 unknown
    int firstOpen;                              // +0x2ae8 (indices below it are skipped by vf11)
};

#endif
