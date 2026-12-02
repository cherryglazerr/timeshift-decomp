// netDRV (RTTI .?AVnetDRV@@), vtable 00db6864, no base classes. Created by gen\gen.py (gen8,
// gen13); hand-written since batch15 (slot signatures, fields), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members: only the fields generated getters/setters use.
#ifndef TYPES_NETDRV_H
#define TYPES_NETDRV_H
#include "NetConnectInfo.h"
#include "NetMsgHeader.h"
#include "NetPeerEntry.h"

struct netDRV {
    virtual ~netDRV();                           // slot 0: 00780e50 (deleting)
    virtual void vf01();                         // slot 1: 00780ef0
    virtual void vf02();                         // slot 2: 00780f00
    virtual void vf03();                         // slot 3: 007810f0
    virtual void vf04();                         // slot 4: 00780aa0
    virtual int vf05();                          // slot 5: 00781110
    virtual int vf06();                          // slot 6: 00781120
    virtual void vf07();                         // slot 7: 00781130
    virtual void vf08();                         // slot 8: 00781150
    virtual int vf09();                          // slot 9: 00781160
    virtual void vf10(int a0);                   // slot 10: 00781170
    virtual int vf11();                          // slot 11: 00781180
    virtual float vf12();                        // slot 12: 00780ab0
    virtual void vf13(NetConnectInfo *info)      // slot 13: 00781190
    {
        unk_18 = info->peer;
        unk_14 = info->unk_04;
    }
    virtual int vf14();                          // slot 14: 007811b0
    virtual int vf15();                          // slot 15: 007811c0
    virtual void vf16();                         // slot 16: 007811d0
    virtual int vf17(int a0);                    // slot 17: 007811e0
    virtual void vf18();                         // slot 18: 007811f0
    virtual int vf19(int a0);                    // slot 19: 00780ac0
    virtual void vf20(int a0, int a1);           // slot 20: 00780ad0
    virtual void vf21(int a0, int a1);           // slot 21: 00780ae0
    virtual int vf22(int a0, int a1);            // slot 22: 00780af0
    virtual void vf23();                         // slot 23: 00781200
    virtual void vf24();                         // slot 24: 00781350
    virtual void vf25();                         // slot 25: 007813b0
    virtual void vf26();                         // slot 26: 00781370
    virtual void vf27();                         // slot 27: 00781230
    virtual void vf28();                         // slot 28: 00781490
    virtual void vf29();                         // slot 29: 00781640
    virtual int vf30();                          // slot 30: 00781650
    virtual int vf31();                          // slot 31: 00781670
    virtual int vf32();                          // slot 32: 00781660
    virtual void vf33();                         // slot 33: 00781680
    virtual void vf34(int a0);                   // slot 34: 00781690
    virtual void vf35();                         // slot 35: 007816a0
    virtual void vf36();                         // slot 36: 007816b0
    virtual void vf37(int a0);                   // slot 37: 00780b00
    virtual void vf38(int a0, NetPeerEntry *entry)   // slot 38: 00781730
    {
        unk_48 = 0;
    }
    virtual int vf39();                          // slot 39: 00781740
    virtual int vf40();                          // slot 40: 00781750
    virtual void vf41();                         // slot 41: 00781760
    virtual int vf42();                          // slot 42: 00781770
    virtual void vf43();                         // slot 43: 00781780
    virtual NetMsgHeader vf44();                 // slot 44: 00780b10 (returns an uninitialised header)
    virtual int vf45();                          // slot 45: 00780b40
    virtual void vf46(int a0);                   // slot 46: 00780b50
    virtual void vf47(int a0, int a1, int a2);   // slot 47: 00780b60
    virtual void vf48(int a0, int a1, int a2);   // slot 48: 00780b70
    virtual void vf49(int a0, int a1, int a2, int a3, int a4); // slot 49: 00780b80
    virtual void vf50(int a0, int a1, int a2);   // slot 50: 00780b90
    virtual void vf51(int a0, int a1);           // slot 51: 00780ba0
    virtual int vf52(int a0);                    // slot 52: 00780bb0
    virtual void vf53(int a0);                   // slot 53: 00780bc0
    virtual void vf54(int a0, int a1);           // slot 54: 00780bd0
    virtual void vf55();                         // slot 55: 00780be0
    virtual void vf56(int a0, int a1);           // slot 56: 00780bf0
    virtual void vf57(int a0);                   // slot 57: 00780c00
    virtual void vf58();                         // slot 58: 00780c10
    virtual void vf59();                         // slot 59: 00780c20
    virtual int vf60();                          // slot 60: 00780c30
    virtual int vf61();                          // slot 61: 00780c40
    virtual int vf62();                          // slot 62: 00780c50
    virtual int vf63(int a0);                    // slot 63: 00780c60
    virtual int vf64(int a0);                    // slot 64: 00780c70
    virtual int vf65();                          // slot 65: 00781700
    virtual int vf66();                          // slot 66: 00781710
    virtual void vf67();                         // slot 67: 00781720
    virtual int vf68(int a0, int a1);            // slot 68: 00780c80
    virtual int vf69();                          // slot 69: 00780c90
    virtual int vf70();                          // slot 70: 00780ca0
    virtual int vf71();                          // slot 71: 00780cb0
    virtual int vf72();                          // slot 72: 00780cc0
    virtual int vf73();                          // slot 73: 00780cd0
    virtual void vf74(int a0, int a1, int a2);   // slot 74: 00780ce0
    virtual void vf75(int a0, int a1, int a2, int a3); // slot 75: 00780cf0
    virtual void vf76(int a0);                   // slot 76: 00780d00
    virtual void vf77(int a0);                   // slot 77: 00780d10
    virtual void vf78(int a0);                   // slot 78: 00780d20
    virtual int vf79(int a0, int a1);            // slot 79: 00781790
    virtual void vf80(int a0);                   // slot 80: 007817a0
    virtual void vf81(int a0);                   // slot 81: 00780d30
    virtual void vf82();                         // slot 82: 007815d0
    virtual void vf83();                         // slot 83: 007813f0
    int unk_04[4];                               // +0x04 unknown
    int unk_14;                                  // +0x14 (NetConnectInfo::unk_04, set by vf13)
    NetPeerDesc *unk_18;                         // +0x18 (NetConnectInfo::peer, set by vf13; cleared by vf18, vf43)
    int unk_1c[11];                              // +0x1c unknown
    int unk_48;                                  // +0x48 (constant from vf08 00781150, read by vf09 00781160)
    int unk_4c;                                  // +0x4c (set by vf10 00781170)
};

#endif
