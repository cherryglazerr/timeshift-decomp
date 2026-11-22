// Batch 3, LTCG part c: built by tools/ltcgbuild.bat, checked by the LTCG check tool.
// Names are placeholders.
#include "../vpad.h"

// ---------------------------------------------------------------------------
// Shared virtual base of game objects: slot 5 returns a type code.

struct AnimChannel {
    char pad[0x1c];
    int speed;                                  // +0x1c
};

struct Object {
    VPAD1(a0) VPAD1(a1)
    virtual void SetActive(int on);             // +0x08
    VPAD1(a3) VPAD1(a4)
    virtual int GetType();                      // +0x14
    VPAD1(b6) VPAD1(b7) VPAD1(b8) VPAD1(b9) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4)
    virtual void Reset();                       // +0x3c
    VPAD1(d6) VPAD1(d7) VPAD1(d8)
    virtual AnimChannel *GetChannel(int i);     // +0x4c
};

struct Anim : virtual Object {
    virtual void AnimV0();
    virtual void Start();                       // +0x04
    virtual void Stop();                        // +0x08
};

// A type-10 object (a weapon) reached through its link interface at +0x308.
struct Linkable : virtual Object {
    virtual void LinkV0();
};

struct WeaponBody {
    virtual void BodyV0();
    char pad[0x300];
};

// WeaponBody fills 0..0x303, so WeaponCore's own vbptr lands at +0x304.
struct WeaponCore : WeaponBody, virtual Object {
};

struct Weapon : WeaponCore, Linkable {
};

struct RigOwner {
    VPAD100(a) VPAD10(b0) VPAD10(b1) VPAD10(b2) VPAD10(b3) VPAD10(b4) VPAD10(b5) VPAD10(b6)
    VPAD10(b7) VPAD10(b8) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4)
    virtual void OnAnimsChanged();              // +0x30c
    char pad004[0x39c - 4];
    unsigned int flags;                         // +0x39c
    char pad3a0[0x3a8 - 0x3a0];
    int animA;                                  // +0x3a8
    int animB;                                  // +0x3ac
    int animC;                                  // +0x3b0
    int animSpeed;                              // +0x3b4
};

struct AnimRig {
    int state;                                  // +0x00
    Anim **anims;                               // +0x04
    int unk08, unk0c;
    Anim *cur[3];                               // +0x10
    Anim *first;                                // +0x1c
    Linkable *link;                             // +0x20
    int curIndex;                               // +0x24
    int unk28, unk2c, unk30, unk34, unk38;      // +0x28
    RigOwner *owner;                            // +0x3c
    Weapon *LinkedWeapon() const
    {
        return (link && link->GetType() == 10) ? static_cast<Weapon *>(link) : 0;
    }
    void Select(int a, int b, int c);
    void Reset(int select);
};

// ---------------------------------------------------------------------------
// 00447cb0: switch to three animations, deactivate a linked weapon, start the first.

// @match 00447cb0 291 ?Select@AnimRig@@ AnimRig::Select
void AnimRig::Select(int a, int b, int c)
{
    cur[0]->Stop();
    cur[1]->Stop();
    cur[2]->Stop();
    cur[0] = anims[a];
    cur[1] = anims[b];
    cur[2] = anims[c];
    cur[0]->Reset();
    cur[1]->Reset();
    cur[2]->Reset();
    if (LinkedWeapon())
        LinkedWeapon()->SetActive(0);
    first = anims[0];
    curIndex = 0;
    cur[0]->Stop();
    cur[curIndex]->Start();
    owner->OnAnimsChanged();
}

// ---------------------------------------------------------------------------
// 00447de0: reset the rig; optionally reselect the owner's animations; reset the
// active ones among anims[1..9] and give their two channels the owner's speed.

// @match 00447de0 203 ?Reset@AnimRig@@ AnimRig::Reset
void AnimRig::Reset(int select)
{
    state = 0;
    unk28 = -1;
    unk2c = 0;
    unk38 = -1;
    unk30 = 0;
    unk34 = 0;
    owner->flags &= ~0x100000;
    if (select)
        Select(owner->animA, owner->animB, owner->animC);
    for (int i = 1; i <= 9; i++) {
        if (anims[i]->GetType()) {
            anims[i]->Reset();
            for (int j = 0; j <= 1; j++) {
                int speed = owner->animSpeed;
                anims[i]->GetChannel(j)->speed = speed;
            }
        }
    }
}

// ---- definitions the link needs (not part of the comparison) ----

struct RigRoots {
    AnimRig *rig;
    void Go();
};

void RigRoots::Go()
{
    volatile int on = 1;
    rig->Reset(on);
}

typedef void (RigRoots::*FnRigRoots)();
volatile FnRigRoots g_rootRig = &RigRoots::Go;

void LTCG_ROOTS_batch3c()
{
    (((RigRoots *)0)->*g_rootRig)();
}
