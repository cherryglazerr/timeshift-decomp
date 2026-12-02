// netDRV_GAMESPY (RTTI .?AVnetDRV_GAMESPY@@), vtable 00db6c84, base netDRV_GAMESPY_TRANSPORT.
// Created by gen\gen.py (gen13); hand-written since batch15 (fields), so the generator skips it.
// Slots whose signature is unknown are declared virtual void vfNN(); slots inherited
// unchanged are not repeated. Members: only the fields generated getters/setters use.
#ifndef TYPES_NETDRV_GAMESPY_H
#define TYPES_NETDRV_GAMESPY_H
#include "netDRV_GAMESPY_TRANSPORT.h"

struct netDRV_GAMESPY : netDRV_GAMESPY_TRANSPORT {
    virtual ~netDRV_GAMESPY();                   // slot 0: 007831d0 (deleting)
    virtual void vf01();                         // slot 1: 00783200
    virtual void vf03();                         // slot 3: 00783270
    virtual void vf13();                         // slot 13: 007832c0
    virtual void vf18();                         // slot 18: 00783530
    virtual int vf22(int a0, int a1);            // slot 22: 00783590
    virtual void vf29();                         // slot 29: 00783ee0
    virtual int vf30();                          // slot 30: 00784010
    virtual int vf32();                          // slot 32: 00784030
    virtual void vf33();                         // slot 33: 00784050
    virtual void vf34(int a0);                   // slot 34: 00784080
    virtual void vf35();                         // slot 35: 00784150
    virtual void vf37(int a0);                   // slot 37: 00784830
    virtual void vf38(int a0, NetPeerEntry *entry);   // slot 38: 00783750
    virtual void vf43();                         // slot 43: 00783aa0
    virtual NetMsgHeader vf44();                 // slot 44: 00783af0 (override of netDRV::vf44)
    virtual void vf48(int a0, int a1, int a2);   // slot 48: 007836e0
    virtual void vf49(int a0, int a1, int a2, int a3, int a4); // slot 49: 00783700
    virtual void vf50(int a0, int a1, int a2);   // slot 50: 00783740
    virtual int vf65();                          // slot 65: 007841d0
    virtual int vf66();                          // slot 66: 00784300
    virtual void vf67();                         // slot 67: 00784310
    virtual int vf68(int a0, int a1);            // slot 68: 00784f90
    virtual int vf71();                          // slot 71: 00782450
    virtual void vf74(int a0, int a1, int a2);   // slot 74: 00784c40
    virtual void vf75(int a0, int a1, int a2, int a3); // slot 75: 00784e70
    virtual void vf76(int a0);                   // slot 76: 00784f60
    virtual void vf87(int peer, int ok);         // slot 87: 00784ad0 (authentication result)
    virtual void vf88();                         // slot 88: 00784b80
    virtual void vf89();                         // slot 89: 00783680
    int unk_21c[2];                              // +0x21c unknown
    int authPeer;                                // +0x224 (peer being authenticated: vf87)
    int unk_228[421];                            // +0x228 unknown
    int unk_8bc;                                 // +0x8bc (read by vf71 00782450)
};

#endif
