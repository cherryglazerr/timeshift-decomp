#ifndef TYPES_RENDERSTATE_H
#define TYPES_RENDERSTATE_H
#include "RenderTarget.h"


// 0094d590
struct RenderState {
    int unk_00[41];
    int altMode;                                // +0xa4
    int unk_a8[74];
    RenderTarget *target;                       // +0x1d0
    bool HasStencil() const
    {
        return target && target->surface && target->surface->stencil;
    }
    unsigned int MaskFor(unsigned int f);
};

#endif
