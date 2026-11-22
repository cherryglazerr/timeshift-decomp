#ifndef TYPES_CHILDMSG_H
#define TYPES_CHILDMSG_H
#include "MsgTarget.h"


extern unsigned char g_childMsgType;            // 00ec8290

// Message 0x43b (004274c0).
struct ChildMsg {
    unsigned char type;
    unsigned char flags;
    unsigned short size;
    MsgTarget *owner;                           // +0x04
    Child *child;                               // +0x08
    int index;                                  // +0x0c
    ChildMsg() : type(g_childMsgType), flags(0x40), child(0), index(-1), size(0x10) {}
};

#endif
