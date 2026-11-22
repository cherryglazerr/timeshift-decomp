#ifndef TYPES_NETSTATS_H
#define TYPES_NETSTATS_H

// Link statistics read by the rate control (0077e890).
struct NetStats {
    int unk_00[124];
    int ping;                                   // +0x1f0
    int bandwidth;                              // +0x1f4
    int jitter;                                 // +0x1f8
    int loss;                                   // +0x1fc
    int updated;                                // +0x200
};

#endif
