#ifndef TYPES_TEAMID_H
#define TYPES_TEAMID_H
#include "Pawn.h"


// One byte, built from a pawn by 007bfe20 (this in eax, pawn on the stack).
struct TeamId {
    unsigned char id;
    TeamId(Pawn *p);
};

#endif
