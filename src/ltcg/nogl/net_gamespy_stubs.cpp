// Link stubs for src/net_gamespy_transport.cpp in the LTCG build, compiled WITHOUT /GL
// (listed in src/ltcg/nogl.txt). Not part of any comparison.
#include "../../types/net_GAMESPY_TRANSPORT.h"

namespace net {

void GAMESPY_TRANSPORT::vf02() { state = 0; }      // 0077f980

void GsConnected() {}                           // 0077f610
void GsReceived() {}                            // 0077f6c0
void GsClosed() {}                              // 0077f6e0
void GsPing() {}                                // 0077f700
void GsUnreachable() {}                         // 0077f710

int __stdcall GAMESPY_TRANSPORT::Startup(GAMESPY_TRANSPORT *t) { return t->state; }     // 00780450
void __stdcall GAMESPY_TRANSPORT::DropPeer(GAMESPY_TRANSPORT *t, int peer) { t->peers[peer].state = 0; }  // 00780540

}

extern "C" unsigned long __stdcall ntohl(unsigned long v) { return v; }
