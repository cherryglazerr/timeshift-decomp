// Batch 17, LTCG part. Gen_00daa210's module is LTCG (its scalar deleting destructor 0066ffc0 is a
// gen11 LTCG record).
#include "../types/gen/Gen_00daa210.h"
#include "../types/vidRENDERER.h"
#include "../types/vidTEXTURE_MGR.h"
#include "../types/gen/Gen_00dbd03c.h"
#include "../types/Session.h"
#include "../types/Random.h"

extern vidRENDERER *g_vidRenderer;              // 010363ec (nogl/vid_pass_stubs.cpp)
extern vidTEXTURE_MGR *g_vidTextures;           // 01033a7c (nogl/vid_pass_stubs.cpp)

static inline txmTEXTURE *FindTexture(const char *name)
{
    return g_vidTextures->Find(name, 0, 1);
}

// Swap a held texture for another, keeping both use counts right.
static inline void SetTexture(txmTEXTURE *&slot, txmTEXTURE *t)
{
    if (t)
        t->AddUser();
    if (slot)
        slot->RemoveUser();
    slot = t;
}

// ---------------------------------------------------------------------------
// Gen_00daa210 slot 126: take the screen size from the renderer and look up the two textures the
// description names.

// @match 00670700 171 ?vf126@Gen_00daa210@@ Gen_00daa210::vf126
int Gen_00daa210::vf126(int)
{
    screenW = (float)g_vidRenderer->curEntry->width;
    screenH = (float)g_vidRenderer->curEntry->height;
    SetTexture(tex0, FindTexture(desc->unk_6c->name));
    SetTexture(tex1, FindTexture(desc->unk_74->name));
    flags |= 4;
    return 1;
}

// ---------------------------------------------------------------------------
// Gen_00dbd03c spawn slot: a new particle from this emitter's settings and the description:
// fixed velocity and rise in remote sessions (and mode 3), random ones (base + range * Random)
// otherwise, and the inverse lifetime when the description has one.

extern Session *g_session;                      // 00fcab34 (nogl/batch17_stubs.cpp)
extern Random g_random;                         // 01096c68 (nogl/batch17_stubs.cpp)
extern const Vec3 g_unitY;                      // 00ec0144 (batch4a.cpp)

// (near, parked: every instruction is the game's (both branches identical, the Random::Next
// inlining included) but the block order: the game lays out the fixed branch after the mode tests
// and the random one after it, our LTCG the other way round. `||` via IsRemote, three inline
// compares and the inverted test all gave our order. Notes: no `and esp,-8` frame once the random
// value is taken as a float (cl drops the rounding under /fp:fast); g_session must not escape in
// the harness or its load cannot move above the particle stores. 5 attempts.)
// 007f7c90 525 ?vf23@Gen_00dbd03c@@ Gen_00dbd03c::vf23
EmitParticle *Gen_00dbd03c::vf23(EmitDesc *d)
{
    EmitParticle *p = vf09();
    p->flags = 0x800;
    p->unk_20 = unk_44;
    p->unk_18 = unk_48;
    p->unk_74 = unk_4c;
    p->unk_94 = d->unk_0c;
    p->unk_a0 = d->unk_50;
    p->unk_a4 = d->unk_10;
    p->unk_98 = d->unk_08;
    p->unk_9c = d->unk_14;
    p->name = name;
    p->unk_84 = 0x40000;
    p->unk_88 = 0x40;
    if (g_session->IsRemote() || g_session->mode == 3) {
        float s = sizeBase;
        p->vel.x = d->dir.x * s;
        p->vel.y = d->dir.y * s;
        p->vel.z = d->dir.z * s;
        float u = -speedBase;
        p->up.x = g_unitY.x * u;
        p->up.y = g_unitY.y * u;
        p->up.z = g_unitY.z * u;
    } else {
        float s = (float)g_random.Next() * sizeRange + sizeBase;
        p->vel.x = d->dir.x * s;
        p->vel.y = d->dir.y * s;
        p->vel.z = d->dir.z * s;
        float u = -((float)g_random.Next() * speedRange + speedBase);
        p->up.x = g_unitY.x * u;
        p->up.y = g_unitY.y * u;
        p->up.z = g_unitY.z * u;
    }
    if ((d->flags & 0x10) && d->life > 1e-6f) {
        p->flags |= 0x8000;
        p->invLife = d->life / sizeBase;
    } else {
        p->invLife = -1.0f;
    }
    if (d->flags & 0x80)
        p->flags |= 0x20000;
    return p;
}

// ---------------------------------------------------------------------------
// Harness.

Gen_00daa210 *volatile g_b17Gen;
volatile int g_b17Sink;
Gen_00dbd03c *volatile g_b17Emitter;
EmitDesc *volatile g_b17Desc;
EmitParticle *volatile g_b17Particle;
Random *volatile g_b17RandomRef = &g_random;
// The game's globals can be reached through pointers; let them escape so that LTCG keeps the
// reloads (batch4 harness rule 2).
vidRENDERER **volatile g_b17RendererRef = &g_vidRenderer;
vidTEXTURE_MGR **volatile g_b17TexturesRef = &g_vidTextures;

void LTCG_ROOTS_batch17_gl()
{
    g_b17Sink = g_b17Gen->Gen_00daa210::vf126(g_b17Sink);
    volatile double align = 0.0;                // keeps this root 8-aligned (batch3 harness rule)
    g_b17Particle = g_b17Emitter->Gen_00dbd03c::vf23(g_b17Desc);
    g_b17Sink = (int)align;
}
