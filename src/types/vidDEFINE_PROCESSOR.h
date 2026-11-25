#ifndef TYPES_VIDDEFINE_PROCESSOR_H
#define TYPES_VIDDEFINE_PROCESSOR_H
#include "vidDEFINE_MASK.h"

// vidDEFINE_PROCESSOR (RTTI .?AVvidDEFINE_PROCESSOR@@, no base), vtable 00db59f8:
// visits shader permutations (vidPASS slots 21 and 22, vidPASS::CountPermutations
// 007a7c70); Visit handles one define mask and returns a count. Abstract; the passes
// derive *_ENUM_CALLBACK classes from it (FOG_COMBO_ENUM_CALLBACK, ...).
class vidDEFINE_PROCESSOR {
public:
    virtual ~vidDEFINE_PROCESSOR() {}           // slot 0: 0076c340 (deleting)
    virtual int Visit(vidDEFINE_MASK mask, int a, int b) = 0;               // slot 1
};

#endif
