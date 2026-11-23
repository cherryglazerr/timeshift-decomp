#ifndef TYPES_NETADDR_H
#define TYPES_NETADDR_H

// A 6-byte network address (007b1300): IPv4 address and port.
#pragma pack(push, 2)
struct NetAddr {
    unsigned int ip;                            // +0x00
    unsigned short port;                        // +0x04
    int IsLocal() const;
};
#pragma pack(pop)

#endif
