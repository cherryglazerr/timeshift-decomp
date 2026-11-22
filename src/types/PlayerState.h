#ifndef TYPES_PLAYERSTATE_H
#define TYPES_PLAYERSTATE_H
#include "TeamInfo.h"


struct PlayerState {
    int unk_00[35];
    TeamInfo *team;                             // +0x8c
};

#endif
