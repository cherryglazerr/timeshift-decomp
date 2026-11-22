#ifndef TYPES_QUEUEDMSG_H
#define TYPES_QUEUEDMSG_H

// 0x1c-byte entry of a MsgQueue, sorted by sequence number (007a0da0).
struct QueuedMsg {
    int unk_00;
    int unk_04;
    short seq;                                  // +0x08
    short unk_0a;
    int unk_0c;
    unsigned char flags;                        // +0x10, bit 0 sorts after the same seq
    unsigned char unk_11[3];
    int unk_14;
    int unk_18;
};

#endif
