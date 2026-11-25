#ifndef TYPES_M3DSPL_H
#define TYPES_M3DSPL_H

// m3dSPL (RTTI .?AVm3dSPL@@, no base classes), vtable 00da794c: base of the m3dSPL_*
// splines. Slot 1 is pure. dim (+0x07) is the number of floats per key. Names unknown.
class m3dSPL {
public:
    virtual ~m3dSPL() { delete[] keys; }        // slot 0: 00615110 (deleting)
    virtual void vf01(float t, int a, int b) = 0;   // slot 1
    virtual void vf02(const float *a, const float *b, float t, float *out);  // 006178e0
    virtual void vf03(float t, int a, int b);   // 00404450
    virtual float vf04(int a, int b, int c, int d); // 00404470
    virtual int vf05(int a, int b);             // 00404480

    unsigned char unk_04[3];
    unsigned char dim;                          // +0x07
    int unk_08[2];
    float *keys;                                // +0x10
};

#endif
