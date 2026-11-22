#ifndef TYPES_MSGQUEUE_H
#define TYPES_MSGQUEUE_H
#include "QueuedMsg.h"


// 007a0da0 (this in eax)
struct MsgQueue {
    QueuedMsg *data;                            // +0x00
    int count;                                  // +0x04
    int Find(const QueuedMsg &key) const;
};

#endif
