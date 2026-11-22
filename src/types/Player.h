#ifndef TYPES_PLAYER_H
#define TYPES_PLAYER_H
#include "Body.h"


struct Player {
    int unk_00[124];
    int team;                                   // +0x1f0
    int unk_1f4[15];
    Body *body;                                 // +0x230
};

#endif
