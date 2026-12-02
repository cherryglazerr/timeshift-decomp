#ifndef TYPES_NETPEERENTRY_H
#define TYPES_NETPEERENTRY_H
#include "NetMsgHeader.h"
#include "NetAddr.h"

// A peer entry passed to netDRV::vf38 and its overrides (007b3550 forwards it as a
// NetPeerMsg). Placeholder name; members only as far as used.
struct NetPeerEntry {
    int unk_00;                                 // +0x00 unknown
    NetMsgHeader hdr;                           // +0x04
    NetAddr addr;                               // +0x14 (6 bytes)
    char name[64];                              // +0x1a
    unsigned char kind;                         // +0x5a
};

#endif
