#ifndef TYPES_VIDSHADER_COUNTER_H
#define TYPES_VIDSHADER_COUNTER_H
#include "vidDEFINE_MASK.h"

// Visits shader permutations (vidPASS slots 21 and 22, vidPASS::CountPermutations
// 007a7c70); slot 1 handles one define mask and returns a count. Name unknown.
class vidSHADER_COUNTER {
public:
    virtual void vf00();
    virtual int Visit(vidDEFINE_MASK mask, int a, int b);                   // slot 1
};

#endif
