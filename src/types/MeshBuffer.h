#ifndef TYPES_MESHBUFFER_H
#define TYPES_MESHBUFFER_H
#include "GeometryDesc.h"


// 00971280
struct MeshBuffer {
    int unk_00[5];
    int vertexCount;                            // +0x14
    int unk_18[4];
    GeometryDesc *geometry;                     // +0x28
};

#endif
