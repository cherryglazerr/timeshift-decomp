#ifndef TYPES_NETADDRESS_H
#define TYPES_NETADDRESS_H

// A sockaddr_in (007ba520); the master server's is at 010808b4.
struct NetAddress {
    short family;                               // +0x00
    unsigned short port;                        // +0x02
    unsigned char ip[4];                        // +0x04
    char zero[8];                               // +0x08
    int ReadChallenge(const char *pkt, unsigned int *challenge) const;
};

#endif
