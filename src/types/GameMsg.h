#ifndef TYPES_GAMEMSG_H
#define TYPES_GAMEMSG_H
#include "PlayerRef.h"


// 00850d40 / 0047eec0
struct GameMsg {
    int type;                                   // +0x00
    int unk_04;
    PlayerRef sender;                           // +0x08
};

#endif
