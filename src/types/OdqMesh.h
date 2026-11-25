#ifndef TYPES_ODQMESH_H
#define TYPES_ODQMESH_H
#include "OdqMeshData.h"

// The object StampArg::mesh points to (+0x28).
struct OdqMesh {
    int unk_00[38];
    OdqMeshData *data;                          // +0x98
};

#endif
