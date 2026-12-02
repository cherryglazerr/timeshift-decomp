#ifndef TYPES_STREAMCACHE_H
#define TYPES_STREAMCACHE_H

struct IDirect3DVertexBuffer9;

// One entry of the stream source cache at 01082058 (12 bytes per stream): what was last sent
// with SetStreamSource (d3dDRIVER::vf62).
struct StreamCache {
    IDirect3DVertexBuffer9 *vb;                 // +0x00
    int offset;                                 // +0x04
    int stride;                                 // +0x08
};

#endif
