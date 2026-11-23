// net::GAMESPY_TRANSPORT (vtable 00db6514): the virtual methods built without LTCG.
// The constructor and destructors are in src/ltcg/net_gamespy_transport_gl.cpp. Slots
// 2, 7, 8, 9, 12, 13 and 15 and the GT2 callbacks pass pointers to GameSpy GT2 SDK
// routines in esi/edi/eax (LTCG conventions of the SDK build) and are not reconstructed.
// This file is also linked into the LTCG build without /GL (src/ltcg/nogl.txt).
#include <string.h>
#include "types/net_GAMESPY_TRANSPORT.h"
#include "types/GT2ConnectionCallbacks.h"
#include "win32_api.h"

namespace net {

// GT2 callbacks of this class (00db6384 / 0077f610 ...; not reconstructed).
void GsConnected();                             // 0077f610
void GsReceived();                              // 0077f6c0
void GsClosed();                                // 0077f6e0
void GsPing();                                  // 0077f700
void GsUnreachable();                           // 0077f710

}

GT2ConnectionCallbacks g_gsCallbacks;           // 0107f8bc

namespace net {

// @match 0077f8d0 165 ?vf01@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::vf01
void GAMESPY_TRANSPORT::vf01()
{
    if (state != 0) {
        Fail("UI_NET_ERR_FATAL");
        return;
    }
    memset(&g_gsCallbacks, 0, sizeof(g_gsCallbacks));
    g_gsCallbacks.connected = GsConnected;
    g_gsCallbacks.received = GsReceived;
    g_gsCallbacks.closed = GsClosed;
    g_gsCallbacks.ping = GsPing;
    if (!Startup(this)) {
        Fail("UI_NET_ERR_SOCKET_UNAVAILABLE");
        return;
    }
    socket->unreachableCallback = GsUnreachable;
    state = 2;
}

// @match 0077fb80 13 ?IsFailed@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::IsFailed
int GAMESPY_TRANSPORT::IsFailed()
{
    return state == -1;
}

// @match 0077fb90 7 ?GetError@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::GetError
const char *GAMESPY_TRANSPORT::GetError()
{
    return error;
}

// @match 0077f4d0 13 ?IsOpen@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::IsOpen
int GAMESPY_TRANSPORT::IsOpen()
{
    return state >= 1;
}

// @match 0077fba0 10 ?vf06@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::vf06
void GAMESPY_TRANSPORT::vf06(int x)
{
    unk_08 = x;
}

// @match 0077fd20 14 ?Disconnect@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::Disconnect
void GAMESPY_TRANSPORT::Disconnect(int peer)
{
    DropPeer(this, peer);
}

// @match 0077fd30 54 ?GetPeerAddr@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::GetPeerAddr
void GAMESPY_TRANSPORT::GetPeerAddr(int peer, NetAddr *out)
{
    if (peer >= 0 && peer < sizeof(peers) / sizeof(peers[0])) {
        out->ip = peers[peer].addr.ip;
        out->port = peers[peer].addr.port;
        return;
    }
    *out = NetAddr();
}

// @match 0077fdb0 12 ?HasPackets@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::HasPackets
int GAMESPY_TRANSPORT::HasPackets()
{
    return packets.count > 0;
}

// @match 0077f4f0 4 ?GetSocket@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::GetSocket
void *GAMESPY_TRANSPORT::GetSocket()
{
    return socket;
}

// @match 007805e0 43 ?SetPeerUserData@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::SetPeerUserData
void GAMESPY_TRANSPORT::SetPeerUserData(int peer, int data)
{
    if (peer < 0 || peer >= sizeof(peers) / sizeof(peers[0]))
        return;
    net_GAMESPY_PEER &p = peers[peer];
    if (p.state == 3 && p.conn != 0)
        p.conn->userData = data;
}

// @match 00780630 27 ?GetLocalAddr@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::GetLocalAddr
void GAMESPY_TRANSPORT::GetLocalAddr(NetAddr *out)
{
    out->ip = ntohl(socket->GetLocalIP());
    out->port = 7777;
}

}
