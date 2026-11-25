#ifndef TYPES_VIDPASS_H
#define TYPES_VIDPASS_H
#include "vidDEFINE_SET.h"
#include "vidDEFINE_MASK.h"
#include "vidRENDER_ITEM.h"
#include "vidSHADER_KEYS.h"
#include "vidDEFINE_PROCESSOR.h"
#include "vidPASS_SURFACE.h"
#include "vidPASS_STATE.h"

struct vidODQ;                                  // vertex data query (vidODQ_* classes)
struct vidPASS_MATERIAL;                        // slot 12 argument 1

// vidPASS (RTTI .?AVvidPASS@@, no base classes), vtable 00db84b4, 0x634 bytes.
// Abstract base of the d3dPASS_* render passes; 15 passes live in vidPASS::passes.
// Virtual methods in vtable slot order; unknown names are vfNN (slot number).
class vidPASS {
public:
    vidPASS();                                  // 007a5ed0 (LTCG: this in edi; not in status.csv)
    virtual ~vidPASS();                         // slot 0: 007a6010 (deleting)
    virtual int vf01(vidRENDER_ITEM *item);                                 // 007a7460
    virtual int vf02(vidRENDER_ITEM *item, int component, vidODQ **out);   // 007a74a0
    virtual const char *GetName() = 0;                                      // slot 3
    virtual int vf04();                                                     // 007a5f00
    virtual void Init();                                                    // 007a6de0
    virtual void Reinit();                                                  // 007a5f10
    virtual void vf07();                                                    // 007a5f20
    virtual int vf08();                                                     // 007a5f30
    virtual int vf09(char type, const char *name) = 0;                      // slot 9
    virtual int vf10(int a, int b, int c);                                  // 007a5f40
    virtual int vf11(int a, int b);                                         // 007a5f50
    virtual void vf12(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // 007a7970
    virtual void vf13(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st) = 0;  // slot 13
    virtual void vf14(int a, int b, int c, int d);                          // 007a5f60
    virtual int vf15();                                                     // 007a5f70
    virtual void vf16(vidRENDER_ITEM *item, int a, int b, int count);       // 007a8170
    virtual void vf17(int a, int b, int c, int d, int e);                   // 007a5f80
    virtual void vf18(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st) = 0;  // slot 18
    virtual void vf19(int a, int b, int c, int d, int e);                   // 007a7fb0
    virtual void vf20(vidPASS_MATERIAL *m, vidPASS_SURFACE *s, vidPASS_STATE *st);  // 007a5f90
    virtual int vf21(vidDEFINE_PROCESSOR *c, vidDEFINE_MASK mask, int a, int flags); // 007a5fa0
    virtual int vf22(vidDEFINE_PROCESSOR *c, int a);                          // 007a5fb0
    virtual void GetKeys(vidSHADER_KEYS *keys, vidDEFINE_MASK mask, int a); // 007a5fc0
    virtual unsigned __int64 GetKey(vidDEFINE_MASK mask);                   // 007a6000

    static int __stdcall CountPermutations(vidDEFINE_PROCESSOR *c, vidDEFINE_MASK mask, int a, int b,
                                 const int *ids, int n);                    // 007a7c70
    static void DestroyAll();                                               // 007a6d30
    static vidPASS *Find(vidRENDER_ITEM *item);                             // 007a6da0
    static int FindIndex(char type, const char *name);                      // 007a63c0

    static vidPASS *passes[15];                                             // 0107ff00

    vidDEFINE_SET defines;                      // +0x04
};

#endif
