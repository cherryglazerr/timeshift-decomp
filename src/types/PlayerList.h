#ifndef TYPES_PLAYERLIST_H
#define TYPES_PLAYERLIST_H
#include "Player.h"


// The object at g_players (01095b6c).
struct PlayerList {
    int unk_00[63];
    int count;                                  // +0xfc
    Player *items[32];                          // +0x100
    Player *Get(int i) const
    {
        if (i < 0 || i >= count)
            return 0;
        return items[i];
    }
};

#endif
