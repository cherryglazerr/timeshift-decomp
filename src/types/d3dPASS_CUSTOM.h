#ifndef TYPES_D3DPASS_CUSTOM_H
#define TYPES_D3DPASS_CUSTOM_H
#include "vidPASS.h"

// d3dPASS_CUSTOM (RTTI .?AVd3dPASS_CUSTOM@@, base vidPASS), vtable 00db885c, 0x634 bytes
// (no members of its own). GetName returns "fill" (fills and remaps of colour/depth).
// Only the slots it overrides are declared, in slot order. The constructor exists only
// inlined (007a6410).
class d3dPASS_CUSTOM : public vidPASS {
public:
    // Define ids of this pass, from Init; vidLAYER::fillFlags bit N selects define N.
    enum {
        FILL_COLOR = 0,
        FILL_DEPTH = 1,
        DEPTH_DOWNSAMPLE = 2,
        MSAA_REMAP_COLOR = 3,
        MSAA_REMAP_DEPTH = 4,
        PS3_GAMMA = 5,
        FILL_DEFINE_COUNT = 6
    };

    virtual ~d3dPASS_CUSTOM();                  // slot 0: 007a6c20 (deleting)
    virtual const char *GetName();                                          // slot 3: 007a6240
    virtual void Init();                                                    // slot 5: 007cd770
    virtual int vf09(char type, const char *name);                          // slot 9: 007a6220
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 12: 007cd830
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 13: 007cd8d0
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 18: 007cd980
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                        // slot 22: 007cdb20
    virtual void GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int a); // slot 23: 007cdac0
};

#endif
