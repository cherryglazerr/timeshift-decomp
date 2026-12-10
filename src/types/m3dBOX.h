#ifndef TYPES_M3DBOX_H
#define TYPES_M3DBOX_H
#include "m3dVOL.h"
#include "Vec3.h"

struct m3dOBB;

// m3dBOX (RTTI .?AVm3dBOX@@, base m3dVOL), vtable 00da788c, 15 slots. An axis-aligned box.
// Only what batch16 used.
struct m3dBOX : m3dVOL {
    // m3dVOL's pure slots, which the box implements (signatures as in m3dVOL.h)
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual int vf04(int a0, int a1, int a2, int a3, int a4);
    virtual void vf06();
    virtual void vf07(int a0);
    virtual int vf08(int a0);
    virtual void vf09(int a0);
    virtual void vf10(int a0, int a1, int a2);   // slot 10: 00620c30 (no status row)
    virtual void vf11(int a0, int a1);
    virtual void vf12(int a0);
    virtual int vf13(const Vec3 *a, const Vec3 *b);   // slot 13: 006227d0 (test against the 8 corners)
    virtual float vf14();                       // slot 14: 004042f0 (no status row)
    Vec3 min;                                   // +0x08
    Vec3 max;                                   // +0x14
    void ToOBB(m3dOBB *out) const;              // 00623000 (placeholder name)
    void Scale(float sx, float sy, float sz);   // 006212a0 (placeholder name; about the centre)
};

#endif
