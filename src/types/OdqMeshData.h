#ifndef TYPES_ODQMESHDATA_H
#define TYPES_ODQMESHDATA_H
#include "vidSTREAM_TABLE.h"

// Vertex stream ids into OdqMeshData::streams (vidODQ_* slot 1).
enum {
    ODQ_STREAM_VERT = 3,                        // vidODQ_VERT 007acd70
    ODQ_STREAM_NORM = 4,                        // vidODQ_NORM 007acef0
    ODQ_STREAM_SKIN = 10,                       // vidODQ_SKIN_INDICES 007ace70
    ODQ_STREAM_COUNT = 20                       // vidODQ_VERT_COLOR 007acff0
};

// Mesh data the vidODQ_* queries read (through StampArg::mesh->data).
struct OdqMeshData {
    vidSTREAM_TABLE *streamTable;               // +0x00 (as vidVERTEX_LAYOUT::streams)
    int unk_04[6];
    void *streams[ODQ_STREAM_COUNT];            // +0x1c
    unsigned char dynVert : 1;                  // +0x6c bit 0 (vidODQ_VERT 007acd20)
    unsigned char dynNorm : 1;                  // +0x6c bit 1 (vidODQ_NORM 007ace90)
    unsigned char unk_6d[0x21];
    unsigned char unk_8e;                       // +0x8e
    int HasDynVert() const { return dynVert; }
    int HasDynNorm() const { return dynNorm; }
};

#endif
