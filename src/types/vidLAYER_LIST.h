#ifndef TYPES_VIDLAYER_LIST_H
#define TYPES_VIDLAYER_LIST_H
#include "vidLAYER.h"

// The layers of a vidPASS_SURFACE (+0x00).
struct vidLAYER_LIST {
    vidLAYER *items;                            // +0x00
    int count;                                  // +0x04

    signed char Find(char kind, int a, int b);  // 0093cae0: index of the layer for a pass kind
    // Index of the first layer of a kind, or -1 (inline; Remove 0093d220).
    int IndexOf(int kind) const
    {
        for (int i = 0; i < count; i++)
            if (items[i].kind == kind)
                return i;
        return -1;
    }
    void Remove(int kind);                      // 0093d220 (placeholder name)
};

#endif
