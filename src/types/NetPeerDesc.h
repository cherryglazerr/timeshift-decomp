#ifndef TYPES_NETPEERDESC_H
#define TYPES_NETPEERDESC_H

// Peer description reached from NetConnectInfo (+0x0c); kept by netDRV at +0x18.
// Placeholder name; members only as far as used.
struct NetPeerDesc {
    int unk_00[7];                              // +0x00 unknown
    unsigned char kind;                         // +0x1c (copied into the join message)
};

#endif
