#ifndef TYPES_HARNESS_BATCH4DROOTS_H
#define TYPES_HARNESS_BATCH4DROOTS_H
#include "../AckWindow.h"


// LTCG harness root for src/ltcg/batch4d.cpp (not a game type).
struct Batch4dRoots {
    AckWindow win;
    int socks[4];
    unsigned short seq;
    unsigned char bit;
    void Go();
};

#endif
