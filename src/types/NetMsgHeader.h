#ifndef TYPES_NETMSGHEADER_H
#define TYPES_NETMSGHEADER_H

// 16-byte header that netDRV::vf44 returns by value (00780b10 returns it uninitialised) and
// messages start with. Placeholder name; contents unknown.
struct NetMsgHeader {
    int unk_00[4];                              // +0x00 unknown
};

#endif
