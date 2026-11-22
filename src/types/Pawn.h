#ifndef TYPES_PAWN_H
#define TYPES_PAWN_H
#include "PlayerState.h"


struct Pawn {
    int unk_00[10];
    PlayerState *state;                         // +0x28
};

#endif
