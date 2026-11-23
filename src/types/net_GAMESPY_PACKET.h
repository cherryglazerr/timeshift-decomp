#ifndef TYPES_NET_GAMESPY_PACKET_H
#define TYPES_NET_GAMESPY_PACKET_H

// A received packet queued by net::GAMESPY_TRANSPORT (20 bytes): header words and an
// owned data buffer.
struct net_GAMESPY_PACKET {
    int peer;                                   // +0x00
    int unk_04;                                 // +0x04
    char *data;                                 // +0x08
    int size;                                   // +0x0c
    int capacity;                               // +0x10

    net_GAMESPY_PACKET() : data(0), size(0), capacity(0) {}
    ~net_GAMESPY_PACKET();                      // out of line (LTCG inlines it into 00780670)
};

#endif
