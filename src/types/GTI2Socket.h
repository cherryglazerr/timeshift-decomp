#ifndef TYPES_GTI2SOCKET_H
#define TYPES_GTI2SOCKET_H

typedef void (*GT2SocketCallback)();

// GameSpy GT2 socket (SDK structure; only the fields Saber code touches).
struct GTI2Socket {
    int unk_00;                                 // +0x00
    unsigned int ip;                            // +0x04 (network order)
    int unk_08[6];
    GT2SocketCallback unreachableCallback;      // +0x20 (set by GAMESPY_TRANSPORT::vf01)

    unsigned int GetLocalIP() const { return ip; }  // gt2GetLocalIP
};

#endif
