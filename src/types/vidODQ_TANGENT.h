#ifndef TYPES_VIDODQ_TANGENT_H
#define TYPES_VIDODQ_TANGENT_H
#include "vidODQ.h"

// vidODQ_TANGENT (RTTI .?AUvidODQ_TANGENT@@, base vidODQ), vtable 00db7e38.
// Only the slots matched so far.
struct vidODQ_TANGENT : public vidODQ {
    virtual void vf00(StampArg *a);             // slot 0: 007acf30

    int tangentSet;                             // +0x20: bit 7+set of OdqMeshData::streamMask
};

#endif
