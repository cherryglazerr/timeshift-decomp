#ifndef TYPES_STAMPARG_H
#define TYPES_STAMPARG_H
#include "OdqMesh.h"

// The argument of the vidODQ_* slots 0 and 1 (007acd20 ...; 007c8c00 for the GRASS
// queries, as Stamped).
struct StampArg {
    unsigned char flags;                        // +0x00 (0x20: vidODQ_SKIN_INDICES 007ace20)
    unsigned char unk_01[3];
    int unk_04[3];
    int faceCount;                              // +0x10 (vidODQ_FACE_IDX 007acca0)
    int value;                                  // +0x14: vertex count
    int unk_18[4];
    OdqMesh *mesh;                              // +0x28
    void FillNormals(void *dst);                // 009b2340 (name guessed)
    // Mesh stream bit test as an int (neg/sbb/neg in vidODQ_TANGENT 007acf30, vidODQ_TEX 007ad050).
    int HasStream(unsigned short bit) const { return mesh ? mesh->data->HasStream(bit) : 0; }
};

#endif
