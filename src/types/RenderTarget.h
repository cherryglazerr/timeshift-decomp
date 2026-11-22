#ifndef TYPES_RENDERTARGET_H
#define TYPES_RENDERTARGET_H
#include "RenderSurface.h"


struct RenderTarget {
    int unk_00[72];
    RenderSurface *surface;                     // +0x120
};

#endif
