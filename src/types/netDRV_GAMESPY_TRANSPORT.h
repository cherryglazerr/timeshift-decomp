// netDRV_GAMESPY_TRANSPORT (RTTI .?AVnetDRV_GAMESPY_TRANSPORT@@), vtable 00db9754, base netDRV.
// Created by gen\gen.py (gen13); hand-written since batch15 (fields), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members: only the fields generated getters/setters use.
#ifndef TYPES_NETDRV_GAMESPY_TRANSPORT_H
#define TYPES_NETDRV_GAMESPY_TRANSPORT_H
#include "netDRV.h"

struct netDRV_GAMESPY_TRANSPORT : netDRV {
    virtual ~netDRV_GAMESPY_TRANSPORT();         // slot 0: 007b2e60 (deleting)
    virtual void vf03();                         // slot 3: 007b2f00
    virtual void vf04();                         // slot 4: 007b2f70
    virtual int vf05();                          // slot 5: 007b2fa0
    virtual int vf06();                          // slot 6: 007b2fb0
    virtual void vf07();                         // slot 7: 007b2fc0
    virtual int vf11();                          // slot 11: 007823e0
    virtual float vf12();                        // slot 12: 007823f0
    virtual void vf13(NetConnectInfo *info);     // slot 13: 007b3060 (connect: send the join message)
    virtual int vf14();                          // slot 14: 007b2fe0
    virtual int vf15();                          // slot 15: 007b2ff0
    virtual void vf16();                         // slot 16: 007b3010
    virtual int vf17(int a0);                    // slot 17: 007b3170
    virtual void vf18();                         // slot 18: 007b3190
    virtual void vf20(int a0, int a1);           // slot 20: 007b31b0
    virtual int vf30();                          // slot 30: 007b36f0
    virtual int vf31();                          // slot 31: 007b3720
    virtual int vf32();                          // slot 32: 007b3710
    virtual void vf33();                         // slot 33: 007b3730
    virtual void vf38(int a0, NetPeerEntry *entry);   // slot 38: 007b3550 (forward a peer entry)
    virtual int vf39();                          // slot 39: 007b3620
    virtual int vf40();                          // slot 40: 007b3630
    virtual void vf41();                         // slot 41: 007b3650
    virtual int vf42();                          // slot 42: 007b36a0
    virtual void vf43();                         // slot 43: 007b36c0
    virtual void vf46(int a0);                   // slot 46: 007b36e0
    virtual void vf47(int a0, int a1, int a2);   // slot 47: 007b31c0
    virtual void vf48(int a0, int a1, int a2);   // slot 48: 007b31e0
    virtual void vf49(int a0, int a1, int a2, int a3, int a4); // slot 49: 007b3200
    virtual void vf50(int a0, int a1, int a2);   // slot 50: 007b3240
    virtual void vf51(int a0, int a1);           // slot 51: 007b3380
    virtual int vf52(int a0);                    // slot 52: 007b33e0
    virtual void vf53(int a0);                   // slot 53: 007b3460
    virtual void vf54(int a0, int a1);           // slot 54: 007b34d0
    virtual void vf56(int a0, int a1);           // slot 56: 007b3250
    virtual void vf57(int a0);                   // slot 57: 007b3310
    virtual void vf58();                         // slot 58: 00782400
    virtual void vf59();                         // slot 59: 00782410
    virtual int vf60();                          // slot 60: 00782420
    virtual void vf75(int a0, int a1, int a2, int a3); // slot 75: 007b3760
    virtual void vf76(int a0);                   // slot 76: 007b37f0
    virtual void vf84();                         // slot 84: 007b3520
    virtual void vf85();                         // slot 85: 007b3530
    virtual void vf86();                         // slot 86: 007b3960
    int unk_50[15];                              // +0x50 unknown
    int mode;                                    // +0x8c (2 = may connect: vf13)
    int unk_90;                                  // +0x90 unknown
    int state;                                   // +0x94 (1, 2 connected; -1 failed: Fail)
    int unk_98;                                  // +0x98 unknown
    int unk_9c;                                  // +0x9c (constant from vf58 00782400, constant from vf59 00782410)
    int unk_a0[2];                               // +0xa0 unknown
    const char *error;                           // +0xa8 (UI error key set by Fail)
    int unk_ac[88];                              // +0xac unknown
    int unk_20c;                                 // +0x20c (cleared by vf13)
    int unk_210[2];                              // +0x210 unknown
    int unk_218;                                 // +0x218 (cleared by vf13)

    // Fail once: the first failure sets the state to -1 and keeps its UI error key.
    void Fail(const char *key)
    {
        if (state != -1) {
            state = -1;
            error = key;
        }
    }
};

#endif
