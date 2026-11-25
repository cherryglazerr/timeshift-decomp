#ifndef TYPES_D3DPASS_DISTORTION_H
#define TYPES_D3DPASS_DISTORTION_H
#include "vidPASS.h"

// d3dPASS_DISTORTION (RTTI .?AVd3dPASS_DISTORTION@@, base vidPASS), vtable 00db89fc,
// 0x634 bytes (no members of its own). The pass named "distort". Only the slots it
// overrides are declared, in slot order. The constructor exists only inlined (007a6410).
class d3dPASS_DISTORTION : public vidPASS {
public:
    // Define ids of this pass, from Init.
    enum {
        DISTORTION_PASS_FILL_DUDV = 0,
        DISTORTION_PASS_DISTORT_FB = 1,
        DISTORTION_SCALE_CONST_MUL_VC_ALPHA = 2,
        DISTORTION_UNCOMPRESSED_NM = 3
    };

    virtual ~d3dPASS_DISTORTION();              // slot 0: 007a6b00 (deleting)
    virtual const char *GetName();                                          // slot 3: 007a62d0
    virtual void Init();                                                    // slot 5: 007ce1b0
    virtual int vf09(char type, const char *name);                          // slot 9: 007a62e0
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 12: 007ce220
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 13: 007ce2e0
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 18: 007ce4d0
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                        // slot 22: 007ce620
    virtual void GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int a); // slot 23: 007ce6d0
};

#endif
