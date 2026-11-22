#ifndef TYPES_NETADDR_H
#define TYPES_NETADDR_H

// A 6-byte network address (007b1300).
struct NetAddr {
    unsigned char b[6];
    int IsLocal() const;
};

#endif
