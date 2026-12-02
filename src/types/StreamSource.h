#ifndef TYPES_STREAMSOURCE_H
#define TYPES_STREAMSOURCE_H
#include "StreamBuffer.h"
#include "StreamFormat.h"

// A vertex stream binding passed to d3dDRIVER::vf62 (007c33b0), which sends it with
// SetStreamSource. Placeholder name; members only as far as used.
struct StreamSource {
    int offset;                                 // +0x00 (bytes into the vertex buffer)
    int unk_04;                                 // +0x04 unknown
    StreamFormat *format;                       // +0x08
    StreamBuffer *buffer;                       // +0x0c
};

#endif
