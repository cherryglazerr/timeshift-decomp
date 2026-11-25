#ifndef TYPES_D3DPASS_ADVANCED_HDR_H
#define TYPES_D3DPASS_ADVANCED_HDR_H
#include "vidPASS.h"

// d3dPASS_ADVANCED_HDR (RTTI .?AVd3dPASS_ADVANCED_HDR@@, base vidPASS), vtable 00db8994,
// 0x634 bytes (no members of its own). The pass named "adv_hdr". Only the slots it
// overrides are declared, in slot order. The constructor exists only inlined (007a6410).
class d3dPASS_ADVANCED_HDR : public vidPASS {
public:
    // Define ids of this pass, from Init (one per HDR step; vidLAYER::mode picks one).
    enum {
        AHDR_COPY = 0,
        AHDR_LUMINANCE = 1,
        AHDR_DOWNSAMPLE_256_64 = 2,
        AHDR_DOWNSAMPLE_64_16 = 3,
        AHDR_DOWNSAMPLE_16_4 = 4,
        AHDR_DOWNSAMPLE_4_1 = 5,
        AHDR_ADAPT = 6,
        AHDR_MAKE_BLOOM = 7,
        AHDR_FINAL_PASS = 8,
        AHDR_BLUR_H = 9,
        AHDR_BLUR_V = 10,
        AHDR_STREAK_0 = 11,
        AHDR_STREAK_1 = 12,
        AHDR_DEBUG = 13,
        AHDR_CHEAP_BLOOM = 14,
        AHDR_CHEAP_FINAL = 15,
        AHDR_COUNT = 16
    };

    virtual ~d3dPASS_ADVANCED_HDR();            // slot 0: 007a6b40 (deleting)
    virtual const char *GetName();                                          // slot 3: 007a62b0
    virtual void Init();                                                    // slot 5: 007cdb90
    virtual int vf09(char type, const char *name);                          // slot 9: 007a6290
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 12: 007cdd60
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 13: 007cddc0
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 18: 007a62c0
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                        // slot 22: 007ce110
    virtual unsigned __int64 GetKey(vidDEFINE_MASK mask);                   // slot 24: 007ce1a0
};

#endif
