#ifndef TYPES_TEXTMSG_H
#define TYPES_TEXTMSG_H

// 0x114-byte network message with a text buffer (006049c0, this in eax).
struct TextMsg {
    unsigned char type;                         // +0x00
    unsigned char flags;                        // +0x01
    unsigned short size;                        // +0x02
    char text[260];                             // +0x04
    int id;                                     // +0x108
    int unk_10c;
    int unk_110;
    TextMsg();
};

#endif
