#ifndef TYPES_DECAL_LOD_ENUM_CALLBACK_H
#define TYPES_DECAL_LOD_ENUM_CALLBACK_H
#include "vidDEFINE_PROCESSOR.h"

// DECAL_LOD_ENUM_CALLBACK (RTTI, base vidDEFINE_PROCESSOR): Visit (slot 1, 007cc880) counts the
// permutations of the defines 3, 4, 5, 0, 2 (only the first three when a has bit 3) for each
// visited mask, passing them to the wrapped processor. Only the slots matched so far.
class DECAL_LOD_ENUM_CALLBACK : public vidDEFINE_PROCESSOR {
public:
    virtual int Visit(vidDEFINE_MASK mask, int a, int b);                   // slot 1: 007cc880
    vidDEFINE_PROCESSOR *inner;                 // +0x04
};

#endif
