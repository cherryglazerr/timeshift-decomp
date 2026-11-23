#ifndef TYPES_NET_GAMESPY_PEER_H
#define TYPES_NET_GAMESPY_PEER_H
#include "NetAddr.h"
#include "GTI2Connection.h"

// One connection slot of a net::GAMESPY_TRANSPORT (16 bytes, 32 of them at +0x10).
struct net_GAMESPY_PEER {
    int state;                                  // +0x00: 0 free, 1 connecting, 2, 3 connected
    NetAddr addr;                               // +0x04
    GTI2Connection *conn;                       // +0x0c

    void Clear()
    {
        state = 0;
        conn = 0;
        addr.ip = 0;
        addr.port = 0;
    }
};

#endif
