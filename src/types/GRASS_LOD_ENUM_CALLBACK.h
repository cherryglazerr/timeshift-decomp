#ifndef TYPES_GRASS_LOD_ENUM_CALLBACK_H
#define TYPES_GRASS_LOD_ENUM_CALLBACK_H
#include "vidDEFINE_PROCESSOR.h"

// GRASS_LOD_ENUM_CALLBACK (RTTI, base vidDEFINE_PROCESSOR): Visit (slot 1, 007c9e60) counts the
// permutations of six defines (111, 0, 1, 2, 3, 8) for each visited mask, passing them to
// the wrapped processor. Only the slots matched so far.
class GRASS_LOD_ENUM_CALLBACK : public vidDEFINE_PROCESSOR {
public:
    virtual int Visit(vidDEFINE_MASK mask, int a, int b);                   // slot 1: 007c9e60
    vidDEFINE_PROCESSOR *inner;                 // +0x04
};

#endif
