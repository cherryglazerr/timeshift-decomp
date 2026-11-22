#ifndef TYPES_POSESTATE_H
#define TYPES_POSESTATE_H
#include "SegPair.h"
#include "Mat4.h"


// 007cd570: its compiler-generated assignment (this in eax, source in ecx).
struct PoseState {
    SegPair limbs[2];                           // +0x00
    SegPair reach[2];                           // +0x30
    Mat4 world;                                 // +0x60
    Mat4 local;                                 // +0xa0
};

#endif
