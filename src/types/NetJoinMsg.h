#ifndef TYPES_NETJOINMSG_H
#define TYPES_NETJOINMSG_H
#include "NetMsgHeader.h"

// Message netDRV_GAMESPY_TRANSPORT::vf13 (007b3060) sends after connecting (92 bytes, from its
// /GS frame; sent up to the end of the name). Placeholder name.
struct NetJoinMsg {
    NetMsgHeader hdr;                           // +0x00
    int unk_10;                                 // +0x10
    unsigned char kind;                         // +0x14 (NetPeerDesc::kind)
    char name[71];                              // +0x15

    NetJoinMsg() { name[0] = 0; }
};

#endif
