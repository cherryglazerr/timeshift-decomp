#ifndef TYPES_VIDODQ_TEX_H
#define TYPES_VIDODQ_TEX_H
#include "vidODQ.h"

// vidODQ_TEX (RTTI .?AVvidODQ_TEX@@, base vidODQ), vtable 00db7e58: texture coordinates.
// Only the slots matched so far. unk_10 (float here) is set from OdqMeshData::unk_78.
class vidODQ_TEX : public vidODQ {
public:
    virtual void vf00(StampArg *a);             // slot 0: 007ad050

    int texSet;                                 // +0x20: bit 2+set of OdqMeshData::streamMask
};

#endif
