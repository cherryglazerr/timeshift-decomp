#ifndef TYPES_VIDLAYER_LIST_H
#define TYPES_VIDLAYER_LIST_H
#include "vidLAYER.h"

// The layers of a vidPASS_SURFACE (+0x00).
struct vidLAYER_LIST {
    vidLAYER *items;                            // +0x00

    signed char Find(char kind, int a, int b);  // 0093cae0: index of the layer for a pass kind
};

#endif
