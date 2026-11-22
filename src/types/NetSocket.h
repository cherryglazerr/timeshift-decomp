#ifndef TYPES_NETSOCKET_H
#define TYPES_NETSOCKET_H

// 007b1c90
struct NetSocket {
    int s;                                      // +0x00
    int unk_04;
    int unk_08;
    int unk_0c;
    int state;                                  // +0x10
};

#endif
