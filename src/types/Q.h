#ifndef TYPES_Q_H
#define TYPES_Q_H
#include "QBufSet.h"

// Row table reached from P (00463880). From +0x08 it is a table of owned blocks, freed one by
// one by the L release functions (00984f40, 00985310, 00985570, 009858f0, 00985b80, 009730f0).
struct Q {
    int unk_00[2];                              // +0x00
    void *bufs[5];                              // +0x08 (00985310)
    int *rows[10];                              // +0x1c (rows[3] freed by L::ReleaseData)
    QBufSet *bufSet;                            // +0x44 (009730f0)
    int *rows2[9];                              // +0x48
};

#endif
