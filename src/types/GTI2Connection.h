#ifndef TYPES_GTI2CONNECTION_H
#define TYPES_GTI2CONNECTION_H

// GameSpy GT2 connection (SDK structure; only the fields Saber code touches).
struct GTI2Connection {
    int unk_00[9];
    int userData;                               // +0x24 (net::GAMESPY_TRANSPORT::vf17)
};

#endif
