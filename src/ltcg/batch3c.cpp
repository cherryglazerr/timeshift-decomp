// Batch 3, LTCG part c: built by tools/ltcgbuild.bat, checked by the LTCG check tool.
// Names are placeholders.
#include "../types/AnimRig.h"
#include "../types/harness/RigRoots.h"

// ---------------------------------------------------------------------------
// Shared virtual base of game objects: slot 5 returns a type code.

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
    unk_28 = -1;
    unk_2c = 0;
    unk_38 = -1;
    unk_30 = 0;
    unk_34 = 0;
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
