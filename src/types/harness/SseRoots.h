#ifndef TYPES_HARNESS_SSEROOTS_H
#define TYPES_HARNESS_SSEROOTS_H
#include "../Mat3.h"
#include "../HeadingCtl.h"


// LTCG harness root for src/ltcg/batch3_sse.cpp (not a game type).
struct SseRoots {
    Mat3 a, b, c;
    HeadingCtl heading;
    void Go();
};

#endif
