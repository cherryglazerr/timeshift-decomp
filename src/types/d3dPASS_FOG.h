#ifndef TYPES_D3DPASS_FOG_H
#define TYPES_D3DPASS_FOG_H
#include "vidPASS.h"

// d3dPASS_FOG (RTTI .?AVd3dPASS_FOG@@, base vidPASS), vtable 00db85ec, 0x634 bytes
// (no members of its own). The pass named "fog". Only the slots it overrides are
// declared, in slot order. The constructor exists only inlined (in 007a6410).
class d3dPASS_FOG : public vidPASS {
public:
    // Define ids of this pass (vidDEFINE_SET::defs index), from Init.
    enum {
        FOG_VIEW = 0,
        FOG_VIEW_OUTSIDE = 1,
        FOG_VIEW_INSIDE = 2,
        FOG_VIEW_CONVEX = 3,
        FOG_VIEW_PL0 = 4,                       // FOG_VIEW_PL0..PL7 = 4..11
        FOG_VIEW_PL1 = 5,
        FOG_VIEW_PL2 = 6,
        FOG_VIEW_PL3 = 7,
        FOG_VIEW_PL4 = 8,
        FOG_VIEW_PL5 = 9,
        FOG_VIEW_PL6 = 10,
        FOG_VIEW_PL7 = 11,
        FOG_USE_TRANSP = 12
    };

    virtual ~d3dPASS_FOG();                     // slot 0: 007a6aa0 (deleting)
    virtual const char *GetName();                                          // slot 3: 007a60d0
    virtual void Init();                                                    // slot 5: 007a5660
    virtual int vf09(char type, const char *name);                          // slot 9: 007a60e0
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 12: 007a5770
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 13: 007a5a70
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 18: 007a5c90
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                        // slot 22: 007a5960
    virtual unsigned __int64 GetKey(vidDEFINE_MASK mask);                   // slot 24: 007a5a20
};

#endif
