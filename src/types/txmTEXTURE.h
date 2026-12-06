#ifndef TYPES_TXMTEXTURE_H
#define TYPES_TXMTEXTURE_H
#include "SharedRef.h"
#include "txmFLAGS.h"
#include "txmIMAGE.h"
#include "txmDESC.h"

// txmTEXTURE (RTTI .?AVtxmTEXTURE@@, no base classes), vtable 00db5554.
// Derived: txmTEXTURE_SW (00db55e4), txmD3D_TEX (00dba9d4).
// Virtual methods in vtable slot order; unknown names are vfNN (slot number).
class txmTEXTURE {
public:
    txmTEXTURE(const char *name, txmFLAGS flags);                           // 007630e0
    virtual ~txmTEXTURE();                      // slot 0: 00763240 (deleting), 00763270
    virtual int vf01(int a, int b, int c, int d);                           // 00762da0
    virtual int vf02(int a, int b, int c, int d);                           // 00762db0
    virtual int vf03(int a, int b, int c);                                  // 00762dc0
    virtual void vf04(int a);                                               // 00762dd0
    virtual int Create(int width, int height, int mips, int format);       // 007633e0
    virtual int vf06(const char *dir, const char *ext, char *out);         // 00763300
    virtual int vf07(int a);                                                // 00763660
    virtual int vf08(const char *path, int b);                              // 00763810
    virtual int vf09(const char *dir, const char *ext);                    // 00764540
    virtual void Unload();                                                  // 007638a0
    virtual int vf11(int a);                                                // 007638d0
    virtual int SetImage(txmIMAGE *img, int force);                         // 00763550
    virtual int vf13(txmDESC *d);                                              // 00763640
    virtual int vf14(int a, int b);                                         // 00762e00
    virtual int vf15(int a);                                                // 00762e10
    virtual int vf16();                                                     // 00762e20
    virtual int vf17(int *w, int *h);                                       // 00762e30
    virtual int vf18(const SharedRef &s);                                   // 00762e40
    virtual int vf19(txmIMAGE *img);                                        // 00762e50
    virtual int vf20(txmDESC *d);                                              // 00762e60
    virtual void vf21();                                                    // 00762e70
    virtual int vf22();                                                     // 00762e80
    virtual void vf23();                                                    // 00762e90

    txmIMAGE *LoadImage(int keep, int b);                                   // 00764020
    txmIMAGE *LoadCube(const char *path, int keep);                         // 007641b0

    SharedRef name;                             // +0x04
    short width;                                // +0x08
    short height;                               // +0x0a
    signed char mips;                           // +0x0c
    unsigned char unk_0d;                       // +0x0d
    short format;                               // +0x0e
    int unk_10;                                 // +0x10
    int nameHash;                               // +0x14
    short unk_18;                               // +0x18
    short id;                                   // +0x1a
    int unk_1c;                                 // +0x1c (use count: AddUser / RemoveUser, 00670700)
    void AddUser() { unk_1c++; }
    void RemoveUser() { unk_1c--; }
    txmFLAGS flags;                             // +0x20
    int unk_24;                                 // +0x24
    signed char unk_28;                         // +0x28
    unsigned char unk_29[3];                    // +0x29
    int unk_2c;                                 // +0x2c
    int unk_30;                                 // +0x30
    txmIMAGE *image;                            // +0x34
};

#endif
