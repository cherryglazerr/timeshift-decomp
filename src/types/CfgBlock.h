#ifndef TYPES_CFGBLOCK_H
#define TYPES_CFGBLOCK_H
#include "CfgEntry.h"


// 009605d0
struct CfgBlock {
    CfgEntry entries[17];                       // +0x00
    int values[8];                              // +0x88
    short s0;                                   // +0xa8
    int i0;                                     // +0xac
    short s1;                                   // +0xb0
    char c0, c1, c2, c3, c4;                    // +0xb2
    CfgBlock &operator=(const CfgBlock &o);
};

#endif
