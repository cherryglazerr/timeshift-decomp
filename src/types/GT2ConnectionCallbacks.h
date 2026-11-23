#ifndef TYPES_GT2CONNECTIONCALLBACKS_H
#define TYPES_GT2CONNECTIONCALLBACKS_H

typedef void (*GT2ConnectionCallback)();

// GameSpy GT2 connection callbacks (SDK structure); the game's copy is at 0107f8bc.
struct GT2ConnectionCallbacks {
    GT2ConnectionCallback connected;            // +0x00
    GT2ConnectionCallback received;             // +0x04
    GT2ConnectionCallback closed;               // +0x08
    GT2ConnectionCallback ping;                 // +0x0c
};

#endif
