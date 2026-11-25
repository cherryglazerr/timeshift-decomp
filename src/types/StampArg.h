#ifndef TYPES_STAMPARG_H
#define TYPES_STAMPARG_H
#include "OdqMesh.h"

// The argument of the vidODQ_* slots 0 and 1 (007acd20 ...; 007c8c00 for the GRASS
// queries, as Stamped).
struct StampArg {
    unsigned char flags;                        // +0x00 (0x20: vidODQ_SKIN_INDICES 007ace20)
    unsigned char unk_01[3];
    int unk_04[4];
    int value;                                  // +0x14
    int unk_18[4];
    OdqMesh *mesh;                              // +0x28
    void FillNormals(void *dst);                // 009b2340 (name guessed)
};

#endif
