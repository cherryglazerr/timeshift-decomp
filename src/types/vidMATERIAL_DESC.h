#ifndef TYPES_VIDMATERIAL_DESC_H
#define TYPES_VIDMATERIAL_DESC_H
#include "vidMATERIAL_PARAMS.h"

// What vidPASS_MATERIAL::desc (+0x28) points at. Name unknown.
struct vidMATERIAL_DESC {
    int unk_00[38];                             // +0x00
    vidMATERIAL_PARAMS *params;                 // +0x98
};

#endif
