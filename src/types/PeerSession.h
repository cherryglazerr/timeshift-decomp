#ifndef TYPES_PEERSESSION_H
#define TYPES_PEERSESSION_H
#include "PeerTable.h"
#include "WinTypes.h"


// 00768760
struct PeerSession {
    int unk_00[738];
    PeerTable peers;                            // +0xb88
    int elapsed;                                // +0x1a40
    DWORD startTime;                            // +0x1a44
    void Restart();
};

#endif
