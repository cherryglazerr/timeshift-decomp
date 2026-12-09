#ifndef TYPES_MATBLOCKOWNER_H
#define TYPES_MATBLOCKOWNER_H
#include "MatBlock.h"

// Holds a MatBlock at +0x120 and saves it to the global save stream (009bbe40). Class
// unknown (no vtable reaches the function).
struct MatBlockOwner {
    int unk_00[72];                             // +0x00
    MatBlock *block;                            // +0x120
    void Save();                                // 009bbe40 (placeholder name)
};

#endif
