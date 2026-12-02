#ifndef TYPES_NETPEERMSG_H
#define TYPES_NETPEERMSG_H
#include "NetMsgHeader.h"
#include <string.h>

// Message netDRV_GAMESPY_TRANSPORT::vf38 (007b3550) sends for a peer entry (88 bytes, from
// its /GS frame; sent up to the end of the name). Placeholder name.
struct NetPeerMsg {
    NetMsgHeader hdr;                           // +0x00
    int unk_10;                                 // +0x10
    unsigned char kind;                         // +0x14
    char name[64];                              // +0x15

    NetPeerMsg() { name[0] = 0; }
    void SetName(const char *s)
    {
        if (s) {
            strncpy(name, s, sizeof(name));
            name[sizeof(name) - 1] = 0;
        } else {
            name[0] = 0;
        }
    }
};

#endif
