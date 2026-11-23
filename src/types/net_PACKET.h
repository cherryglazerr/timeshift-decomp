#ifndef TYPES_NET_PACKET_H
#define TYPES_NET_PACKET_H

// A received packet as handed out by net::TRANSPORT::vf15 (the game's is at 010d0178).
struct net_PACKET {
    int peer;                                   // +0x00
    int unk_04;                                 // +0x04
    const char *data;                           // +0x08 (0 when empty)
    int size;                                   // +0x0c
};

#endif
