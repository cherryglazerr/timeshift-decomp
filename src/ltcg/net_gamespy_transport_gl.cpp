// net::GAMESPY_TRANSPORT (vtable 00db6514): the functions that need the LTCG build. The
// constructor receives this in esi and the destructors free through the inlined operator
// delete (007f5290, pointer in eax); ReadPacket calls OwnedArray::RemoveFront with the
// array in edi. The other methods are in src/net_gamespy_transport.cpp (linked here
// without /GL through src/ltcg/nogl.txt).
// @flags /O2 /Ob1 /Oy /GS /Gy /arch:SSE /fp:fast
#include "../types/net_GAMESPY_TRANSPORT.h"

net_PACKET g_gsPacket;                          // 010d0178

namespace net {

// ---------------------------------------------------------------------------
// net::TRANSPORT: the base's only non-abstract slots (its vtable is emitted here).

// @match 0077f4a0 3 ?SetPeerUserData@TRANSPORT@net@@ net::TRANSPORT::SetPeerUserData
void TRANSPORT::SetPeerUserData(int, int) {}

// @match 0077f4b0 29 ??_GTRANSPORT@net@@ net::TRANSPORT::`scalar deleting destructor'

// ---------------------------------------------------------------------------

// @match 0077f820 28 ??_GGAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::`scalar deleting destructor'
}


// near (not matched): 00780670 49 ??1?$OwnedArray@Unet_GAMESPY_PACKET@@@@ OwnedArray<net_GAMESPY_PACKET>::~OwnedArray
// Out of line because this module is built with /Ob1 and OwnedArray's methods are
// defined outside the class (not implicitly inline). Same convention as the game
// (this in esi); it differs only in reading the element's buffer: the game has
// lea eax,[ebx+eax+8] / mov eax,[eax], ours mov eax,[ebx+eax+8] (47 vs 49 bytes).

// @match 0077f860 106 ??1GAMESPY_TRANSPORT@net@@UAE@XZ net::GAMESPY_TRANSPORT::~GAMESPY_TRANSPORT
// It calls the out-of-line OwnedArray destructor (00780670); no noinline needed
// with /Ob1 (batch12).

namespace net {

GAMESPY_TRANSPORT::~GAMESPY_TRANSPORT()
{
    vf02();
}

}

// near (not matched): 007806b0 77 ?RemoveFront@?$OwnedArray@Unet_GAMESPY_PACKET@@@@ OwnedArray<net_GAMESPY_PACKET>::RemoveFront
// Same convention as the game (array in edi, n pushed, ret 4); the same lea / mov
// difference as 00780670 (75 vs 77 bytes).

// near (not matched): 0077fdc0 179 ?ReadPacket@GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::ReadPacket
// It calls the out-of-line OwnedArray::RemoveFront (007806b0) with n pushed. First
// difference at +0x1d: the game stores current.unk_04 before `push esi`.

namespace net {

net_PACKET *GAMESPY_TRANSPORT::ReadPacket()
{
    if (packets.count <= 0)
        return 0;
    net_GAMESPY_PACKET *p = packets.data;
    current.peer = p->peer;
    current.unk_04 = p->unk_04;
    char *data = current.data;
    current.data = p->data;
    p->data = data;
    int size = current.size;
    current.size = p->size;
    p->size = size;
    int capacity = current.capacity;
    current.capacity = p->capacity;
    p->capacity = capacity;
    g_gsPacket.peer = current.peer;
    g_gsPacket.unk_04 = current.unk_04;
    if (current.size > 0)
        g_gsPacket.data = current.data;
    else
        g_gsPacket.data = 0;
    g_gsPacket.size = current.size;
    packets.RemoveFront(1);
    return &g_gsPacket;
}

// near (not matched): 0077f7b0 99 ??0GAMESPY_TRANSPORT@net@@ net::GAMESPY_TRANSPORT::GAMESPY_TRANSPORT
// The game calls it (0064e440: operator new, then this in esi); with /Ob1 it stays a
// call. Still no `and esp,-8` frame in our link.
GAMESPY_TRANSPORT::GAMESPY_TRANSPORT()
{
    socket = 0;
    memset(peers, 0, sizeof(peers));
    unk_08 = 0;
    state = 0;
    error = "";
}

// ---------------------------------------------------------------------------
// Stand-ins for the slots not reconstructed (not compared); the LTCG link needs the
// whole vtable. They call GameSpy GT2 SDK routines with register arguments. vf02 (called
// directly by the destructor) is in nogl/net_gamespy_stubs.cpp so that it stays a call.

int GAMESPY_TRANSPORT::vf07(const NetAddr *, const void *, int) { return 0; }
int GAMESPY_TRANSPORT::vf08(int) { return 0; }
void GAMESPY_TRANSPORT::vf09(int, const char *) {}
void GAMESPY_TRANSPORT::vf12(int, int, int) {}
void GAMESPY_TRANSPORT::vf13() {}

}

// ---------------------------------------------------------------------------
// Harness: the game constructs it once (0064e440) and deletes it through the vtable.

// The factory is called through a volatile pointer, so its stack alignment is unknown and
// the constructor keeps its own aligned frame, as in the game.

net::GAMESPY_TRANSPORT *volatile g_gsTransport;
net::TRANSPORT *volatile g_gsBase;

static net::GAMESPY_TRANSPORT *MakeGsTransport()
{
    return new net::GAMESPY_TRANSPORT;
}

static net::GAMESPY_TRANSPORT *MakeGsTransport2()
{
    return new net::GAMESPY_TRANSPORT;
}

net::GAMESPY_TRANSPORT *(*volatile g_makeGsTransport)() = MakeGsTransport;
net::GAMESPY_TRANSPORT *(*volatile g_makeGsTransport2)() = MakeGsTransport2;
volatile int g_gsDropCount;

void LTCG_ROOTS_net_gamespy_transport_gl()
{
    g_gsTransport = g_makeGsTransport();
    g_gsTransport = g_makeGsTransport2();
    g_gsTransport->packets.RemoveFront(g_gsDropCount);   // a second caller keeps n a parameter
    g_gsTransport->ReadPacket();
    delete g_gsTransport;
    delete g_gsBase;
}
