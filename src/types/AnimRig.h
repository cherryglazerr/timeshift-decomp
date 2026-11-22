#ifndef TYPES_ANIMRIG_H
#define TYPES_ANIMRIG_H
#include "Anim.h"
#include "Linkable.h"
#include "Weapon.h"
#include "RigOwner.h"


// 00447cb0 / 00447de0
struct AnimRig {
    int state;                                  // +0x00
    Anim **anims;                               // +0x04
    int unk_08;
    int unk_0c;
    Anim *cur[3];                               // +0x10
    Anim *first;                                // +0x1c
    Linkable *link;                             // +0x20
    int curIndex;                               // +0x24
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    RigOwner *owner;                            // +0x3c
    Weapon *LinkedWeapon() const
    {
        return (link && link->GetType() == 10) ? static_cast<Weapon *>(link) : 0;
    }
    void Select(int a, int b, int c);
    void Reset(int select);
};

#endif
