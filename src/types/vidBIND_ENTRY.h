#ifndef TYPES_VIDBIND_ENTRY_H
#define TYPES_VIDBIND_ENTRY_H
#include "vidBIND_MODE.h"

class txmTEXTURE;

// One saved texture binding of vidRENDERER's bind stack (+0x120; popped by 00770050 into
// slot 34). Placeholder name.
struct vidBIND_ENTRY {
    vidBIND_MODE mode;                          // +0x00
    int stage;                                  // +0x04
    txmTEXTURE *tex;                            // +0x08
};

#endif
