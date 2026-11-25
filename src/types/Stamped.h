#ifndef TYPES_STAMPED_H
#define TYPES_STAMPED_H
#include "vidODQ.h"


// 007c8c00 / 007c8e20 / 007c9030 / 007c9220: slot 0 of vidODQ_GRASS_* queries (vtables
// 00dbabf0, 00dbac00, 00dbac10, 00dbac20), named before their classes were known.
struct Stamped : vidODQ {
    void Set01000000(StampArg *a);
    void Clear80000000(StampArg *a);
    void Set02000000(StampArg *a);
    void Set04000000(StampArg *a);
};

#endif
