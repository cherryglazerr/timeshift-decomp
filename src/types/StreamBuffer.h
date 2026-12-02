#ifndef TYPES_STREAMBUFFER_H
#define TYPES_STREAMBUFFER_H
#include "IDirect3DVertexBuffer9.h"

// A Direct3D vertex buffer with a write position: the buffer of a StreamSource (+0x0c) and
// the pools of d3dVBUF_MNG (+0x10). Placeholder name; members only as far as used.
struct StreamBuffer {
    unsigned int flags;                         // +0x00 (bit 1: not counted in g_vbLocks)
    int unk_04;                                 // +0x04 unknown
    int pos;                                    // +0x08 (next free byte, 16-aligned when a block starts)
    int capacity;                               // +0x0c (bytes)
    int unk_10[29];                             // +0x10 unknown
    IDirect3DVertexBuffer9 *vb;                 // +0x84
    int lockCount;                              // +0x88
};

#endif
