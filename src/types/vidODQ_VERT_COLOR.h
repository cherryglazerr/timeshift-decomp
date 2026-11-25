#ifndef TYPES_VIDODQ_VERT_COLOR_H
#define TYPES_VIDODQ_VERT_COLOR_H
#include "vidODQ.h"

// vidODQ_VERT_COLOR (RTTI, base vidODQ), vtable 00db7e48.
class vidODQ_VERT_COLOR : public vidODQ {
public:
    virtual void vf00(StampArg *a);             // 007acfc0
    virtual void *vf01(StampArg *a, int b);     // 007acff0

    int colorSet;                               // +0x20: stream id, 0..19
};

#endif
