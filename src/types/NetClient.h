#ifndef TYPES_NETCLIENT_H
#define TYPES_NETCLIENT_H
#include "NetConn.h"


// The object at g_netClient (00fcaba8); 0064f3d0 / 0064f5d0.
struct NetClient {
    int unk_00[11];
    NetConn *conn;                              // +0x2c
    int unk_30[38];
    float timeLeft;                             // +0xc8
    int unk_cc[35];
    char errorText[64];                         // +0x158
    const char *GetErrorText();
};

#endif
