#ifndef TYPES_TXMMANAGER_H
#define TYPES_TXMMANAGER_H
#include "txmTEXTURE.h"

// txmMANAGER (RTTI .?AVtxmMANAGER@@, no base classes), vtable 00db55b8: the texture
// manager. Names unknown.
class txmMANAGER {
public:
    virtual ~txmMANAGER();                      // slot 0: 00764b50 (deleting), 00764b90
    virtual void vf01(int a);                   // 007661d0
    virtual int vf02();                         // 007661f0: textures with bit 16 or 20 first
    virtual void vf03();                        // 007662a0
    virtual int vf04(int a, int b, int c);      // 007662f0
    virtual void vf05();                        // 00766350
    virtual int vf06(int a);                    // 007663a0
    virtual int vf07(int a);                    // 00766400
    virtual int vf08(int a, int b);             // 00762f40
    virtual void vf09(int a, int b, int c);     // 00762fc0

    int unk_04[83];                             // +0x04
    txmTEXTURE **textures;                      // +0x150
    int numTextures;                            // +0x154
    int unk_158[18];                            // +0x158
    int frame;                                  // +0x1a0, incremented by vf01
    float frameTime;                            // +0x1a4, cleared by vf01
    unsigned int flags;                         // +0x1a8
};

#endif
