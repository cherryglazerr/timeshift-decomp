#ifndef TYPES_NETCONNECTINFO_H
#define TYPES_NETCONNECTINFO_H
#include "NetPeerDesc.h"

// Argument of netDRV::vf13 (00781190) and its overrides. Placeholder name; members only as
// far as used.
struct NetConnectInfo {
    int unk_00;                                 // +0x00 unknown
    int unk_04;                                 // +0x04 (kept by netDRV at +0x14)
    int unk_08;                                 // +0x08 unknown
    NetPeerDesc *peer;                          // +0x0c (kept by netDRV at +0x18)
};

#endif
