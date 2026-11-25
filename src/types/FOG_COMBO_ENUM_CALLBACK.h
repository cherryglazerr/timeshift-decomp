#ifndef TYPES_FOG_COMBO_ENUM_CALLBACK_H
#define TYPES_FOG_COMBO_ENUM_CALLBACK_H
#include "vidDEFINE_PROCESSOR.h"

// FOG_COMBO_ENUM_CALLBACK (RTTI .?AVFOG_COMBO_ENUM_CALLBACK@@, base vidDEFINE_PROCESSOR),
// vtable 00db80c0, 8 bytes. d3dPASS_FOG::vf22 (007a5960) wraps the caller's processor
// in one on the stack: every mask with FOG_VIEW_INSIDE is visited again with the plane
// defines FOG_VIEW_PL0..PL7 added one by one.
class FOG_COMBO_ENUM_CALLBACK : public vidDEFINE_PROCESSOR {
public:
    FOG_COMBO_ENUM_CALLBACK(vidDEFINE_PROCESSOR *p) : inner(p) {}
    virtual ~FOG_COMBO_ENUM_CALLBACK() {}       // slot 0: 007a5930 (deleting)
    virtual int Visit(vidDEFINE_MASK mask, int a, int b);                   // slot 1: 007a5870

    vidDEFINE_PROCESSOR *inner;                 // +0x04
};

#endif
