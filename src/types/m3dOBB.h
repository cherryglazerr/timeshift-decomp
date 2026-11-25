#ifndef TYPES_M3DOBB_H
#define TYPES_M3DOBB_H
#include "Vec3.h"

// m3dOBB (RTTI .?AVm3dOBB@@, base m3dVOL, vtable 00da78cc): an oriented box: corner
// origin, three edge axes and the edge lengths. Slots not reconstructed are vfNN.
struct m3dOBB {
    virtual ~m3dOBB();                          // slot 0: 0042bb00
    virtual void vf01();                        // 00628680
    virtual void vf02();                        // 006287d0
    virtual void vf03();                        // 00628ac0
    virtual void vf04();                        // 00629840
    virtual void vf05();                        // 0062a2e0
    virtual void vf06();                        // 00629ad0
    virtual void vf07();                        // 00629a60
    virtual void vf08();                        // 00629ae0
    virtual void GetCenter(Vec3 *out) const;    // 00629b90
    virtual void vf10();                        // 00629c80
    virtual void vf11();                        // 00629fb0
    virtual void vf12();                        // 0062a2f0
    virtual void vf13();                        // 0062a3f0
    virtual void vf14();                        // 0042bab0

    int unk_04;                                 // +0x04
    Vec3 origin;                                // +0x08
    Vec3 axis[3];                               // +0x14
    Vec3 size;                                  // +0x38
};

#endif
