#ifndef TYPES_LOOKUPOUT_H
#define TYPES_LOOKUPOUT_H
#include "LookupInfo.h"
#include "LookupSlot.h"

// What Gen_0095e780 slot 19 fills (Gen_00d77f38::vf19 00460fd0): an entry looked up by id, its
// value at 0 and a weight in [0, 1]. Constructed by Gen_0095e780::vf27 (0096ea60). Placeholder name.
struct LookupOut {
    float value;                                // +0x00 (info->Evaluate(0))
    float weight;                               // +0x04
    LookupInfo *info;                           // +0x08
    int id;                                     // +0x0c (-1: none)
    int unk_10;                                 // +0x10
    LookupOut() : value(0.0f), weight(g_one), info(0), id(-1), unk_10(0) {}
};

#endif
