#ifndef TYPES_PLAYERREF_H
#define TYPES_PLAYERREF_H
#include "Player.h"


struct PlayerRef {
    Player **p;
    bool Is(const Player *o) const
    {
        if (p == 0)
            return o == 0;
        return *p == o;
    }
    Player *Get() const
    {
        if (p)
            return *p;
        return 0;
    }
};

#endif
