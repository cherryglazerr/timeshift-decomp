#ifndef TYPES_SMALLMSG_H
#define TYPES_SMALLMSG_H

extern unsigned char g_smallMsgType;            // 00ec823c

// 12-byte network message (005ec3d0, this in eax).
struct SmallMsg {
    unsigned char type;                         // +0x00
    unsigned char flags;                        // +0x01
    unsigned short size;                        // +0x02
    short value;                                // +0x04
    short unk_06;
    int unk_08;
    SmallMsg();
};

#endif
