#ifndef TYPES_BOUNDSSOURCE_H
#define TYPES_BOUNDSSOURCE_H
#include "Quad16.h"


// 00780b10
struct BoundsSource {
    Quad16 GetBounds() const;
};

#endif
