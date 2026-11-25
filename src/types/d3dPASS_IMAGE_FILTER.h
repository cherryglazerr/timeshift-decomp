#ifndef TYPES_D3DPASS_IMAGE_FILTER_H
#define TYPES_D3DPASS_IMAGE_FILTER_H
#include "vidPASS.h"

// d3dPASS_IMAGE_FILTER (RTTI .?AVd3dPASS_IMAGE_FILTER@@, base vidPASS), vtable 00db8a64,
// 0x634 bytes (no members of its own). The pass named "image_filter": the full-screen
// filters (FMV, time control, death/damage, blur, depth of field). Only the slots it
// overrides are declared, in slot order. The constructor exists only inlined (007a6410).
class d3dPASS_IMAGE_FILTER : public vidPASS {
public:
    // Define ids of this pass, from Init. The layer's mode (vidLAYER::mode) selects one;
    // 007cea90 (a switch, index in esi) sets the defines of filters 0-22.
    enum {
        FMV_PASS = 0,
        FMV_TEXTURE = 1,
        TIMECONTROL_PASS = 2,
        TIMECONTROL_PREPASS = 3,
        TIMECONTROL_PASS_SLOW = 4,
        TIMECONTROL_PASS_STOP = 5,
        TIMECONTROL_PASS_REVERSE = 6,
        DEATH_PASS_0 = 7,
        DEATH_PASS_1 = 8,
        DAMAGE_PASS_0 = 9,
        DAMAGE_PASS_1 = 10,
        SATURATION_PASS = 11,
        RADIAL_BLUR_PASS = 12,
        PART_BLUR_PASS_0 = 13,
        PART_BLUR_PASS_1 = 14,
        PACK_DEPTH_TO_RGB = 15,
        MOTION_BLUR = 16,
        DOF = 17,
        DOF_CIN = 18,
        DOF_DOWNSAMPLE = 19,
        DOF_BLUR_PASS_0 = 20,
        DOF_BLUR_PASS_1 = 21,
        PART_BLUR_EDGE = 22,
        PAIN_MP = 23
    };

    virtual ~d3dPASS_IMAGE_FILTER();            // slot 0: 007a6b20 (deleting)
    virtual const char *GetName();                                          // slot 3: 007a6300
    virtual void Init();                                                    // slot 5: 007ce760
    virtual int vf09(char type, const char *name);                          // slot 9: 007a6310
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 12: 007cea30
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 13: 007cec40
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // slot 18: 007cf420
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                        // slot 22: 007cf4c0
    virtual void GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int a); // slot 23: 007cf5f0
};

#endif
