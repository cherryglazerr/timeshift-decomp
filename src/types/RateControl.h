#ifndef TYPES_RATECONTROL_H
#define TYPES_RATECONTROL_H
#include "NetStats.h"


// 0x6c-byte per-connection send-rate control (0077e890). state: 1 start, 2 steady,
// 3 backed off, 4 probing.
struct RateControl {
    int state;                                  // +0x00
    NetStats *stats;                            // +0x04
    int unk_08;
    int rate;                                   // +0x0c
    int savedRate;                              // +0x10
    int savedPing;                              // +0x14
    int tries;                                  // +0x18
    int unk_1c;
    int unk_20;
    int peak;                                   // +0x24
    int wasLow;                                 // +0x28
    unsigned long stateTime;                    // +0x2c
    int unk_30;
    int startPing;                              // +0x34
    int startBandwidth;                         // +0x38
    int startJitter;                            // +0x3c
    int startLoss;                              // +0x40
    int bestPing;                               // +0x44
    int unk_48[5];
    int minRate;                                // +0x5c
    int maxRate;                                // +0x60
    int unk_64;
    int unk_68;
};

#endif
