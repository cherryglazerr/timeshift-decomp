#ifndef TYPES_NET_GAMESPY_TRANSPORT_H
#define TYPES_NET_GAMESPY_TRANSPORT_H
#include "net_TRANSPORT.h"
#include "net_GAMESPY_PEER.h"
#include "GTI2Socket.h"
#include "OwnedArray.h"
#include "net_GAMESPY_PACKET.h"

namespace net {

// net::GAMESPY_TRANSPORT (RTTI .?AVGAMESPY_TRANSPORT@net@@, base net::TRANSPORT),
// vtable 00db6514. Network transport over the GameSpy GT2 SDK.
class GAMESPY_TRANSPORT : public TRANSPORT {
public:
    GAMESPY_TRANSPORT();                                                  // 0077f7b0
    virtual ~GAMESPY_TRANSPORT();                       // slot 0: 0077f820 (deleting), 0077f860
    virtual void vf01();                                                  // 0077f8d0
    virtual void vf02();                                                  // 0077f980
    virtual int IsFailed();                                               // 0077fb80
    virtual const char *GetError();                                       // 0077fb90
    virtual int IsOpen();                                                 // 0077f4d0
    virtual void vf06(int x);                                             // 0077fba0
    virtual int vf07(const NetAddr *addr, const void *data, int len);     // 0077fbb0
    virtual int vf08(int peer);                                           // 0077fca0
    virtual void vf09(int peer, const char *reason);                      // 0077fcf0
    virtual void Disconnect(int peer);                                    // 0077fd20
    virtual void GetPeerAddr(int peer, NetAddr *out);                     // 0077fd30
    virtual void vf12(int peer, int a, int b);                            // 0077fd70
    virtual void vf13();                                                  // 0077fb40
    virtual int HasPackets();                                             // 0077fdb0
    virtual net_PACKET *ReadPacket();                                     // 0077fdc0
    virtual void *GetSocket();                                            // 0077f4f0
    virtual void SetPeerUserData(int peer, int data);                     // 007805e0
    virtual void GetLocalAddr(NetAddr *out);                              // 00780630

    static int __stdcall Startup(GAMESPY_TRANSPORT *t);                   // 00780450
    static void __stdcall DropPeer(GAMESPY_TRANSPORT *t, int peer);       // 00780540

    // Sets the error state once (state -1) with a UI message id.
    void Fail(const char *msg)
    {
        if (state != -1) {
            state = -1;
            error = msg;
        }
    }

    int unk_04;                                 // +0x04
    int unk_08;                                 // +0x08
    GTI2Socket *socket;                         // +0x0c
    net_GAMESPY_PEER peers[32];                 // +0x10
    int state;                                  // +0x210: 0 closed, 2 open, -1 failed
    const char *error;                          // +0x214
    OwnedArray<net_GAMESPY_PACKET> packets;     // +0x218: received, not yet read
    net_GAMESPY_PACKET current;                 // +0x224: the packet vf15 hands out
};

}

#endif
