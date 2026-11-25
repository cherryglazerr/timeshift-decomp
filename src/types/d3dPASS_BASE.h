#ifndef TYPES_D3DPASS_BASE_H
#define TYPES_D3DPASS_BASE_H
#include "vidPASS.h"

// d3dPASS_BASE (RTTI .?AVd3dPASS_BASE@@, base vidPASS), vtable 00db8584, 0x634 bytes
// (no members of its own). The pass named "base"; vidPASS::passes[7] (0107ff1c).
// Only the slots it overrides are declared.
class d3dPASS_BASE : public vidPASS {
public:
    virtual ~d3dPASS_BASE();                    // slot 0: 007a6a80 (deleting)
    virtual const char *GetName();                                          // 007a60c0
    virtual void Init();                                                    // 007a4ef0
    virtual int vf09(char type, const char *name);                          // 007a4f10
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // 007a4f30
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // 007a5230
    virtual int vf15();                                                     // 007a5400
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // 007a5260
    virtual void vf20(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // 007a4fa0
    virtual int vf21(vidDEFINE_PROCESSOR *c, vidDEFINE_MASK mask, int a, int flags); // 007a5170
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                          // 007a50f0
    virtual void GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int a); // 007a5410
};

#endif
