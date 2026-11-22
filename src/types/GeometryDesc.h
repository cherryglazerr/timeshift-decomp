#ifndef TYPES_GEOMETRYDESC_H
#define TYPES_GEOMETRYDESC_H
#include "VertexFormat.h"


struct GeometryDesc {
    int unk_00[38];
    VertexFormat *format;                       // +0x98
};

#endif
