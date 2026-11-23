#ifndef TYPES_NET_TRANSPORT_H
#define TYPES_NET_TRANSPORT_H
#include "NetAddr.h"
#include "net_PACKET.h"

namespace net {

// net::TRANSPORT (RTTI .?AVTRANSPORT@net@@), vtable 00db64c4: abstract except the
// destructor (0077f4b0) and slot 17 (0077f4a0). Slot names follow GAMESPY_TRANSPORT.
class TRANSPORT {
public:
    virtual ~TRANSPORT() {}
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual int IsFailed() = 0;
    virtual const char *GetError() = 0;
    virtual int IsOpen() = 0;
    virtual void vf06(int x) = 0;
    virtual int vf07(const NetAddr *addr, const void *data, int len) = 0;
    virtual int vf08(int peer) = 0;
    virtual void vf09(int peer, const char *reason) = 0;
    virtual void Disconnect(int peer) = 0;
    virtual void GetPeerAddr(int peer, NetAddr *out) = 0;
    virtual void vf12(int peer, int a, int b) = 0;
    virtual void vf13() = 0;
    virtual int HasPackets() = 0;
    virtual net_PACKET *ReadPacket() = 0;
    virtual void *GetSocket() = 0;
    virtual void SetPeerUserData(int peer, int data);                    // 0077f4a0
    virtual void GetLocalAddr(NetAddr *out) = 0;
};

}

#endif
