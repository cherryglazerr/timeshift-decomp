#ifndef TYPES_GAUGE_H
#define TYPES_GAUGE_H

struct Gauge {
    float level;                                // +0x00
    float target;                               // +0x04
    void SetLevel(float f);                     // 00586520 (this in eax)
};

#endif
