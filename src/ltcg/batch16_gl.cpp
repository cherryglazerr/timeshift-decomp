// Batch 16, LTCG part. Gen_00d79e18's module is LTCG (its deleting destructor 00478fb0 frees
// through 007f5290 in eax).
#include "../types/gen/Gen_00d79e18.h"
#include "../types/gen/Gen_00d77f38.h"

float __stdcall SqrtF(float x);                 // 00403810 (nogl_stubs.cpp)
float __stdcall MapRange(float y0, float y1, float x0, float x1, float x);   // 00403830 (batch3_sse.cpp)

// ---------------------------------------------------------------------------
// Gen_00d79e18 slot 76: more than one of the listed team-1 players stands within 30 units of who
// and accepts arg (their slot 197).

// @match 004791d0 245 ?vf76@Gen_00d79e18@@ Gen_00d79e18::vf76
int Gen_00d79e18::vf76(Player *who, int arg)
{
    Vec3 p;
    who->body->GetPosition(&p);
    int n = 0;
    for (int i = 0; i < count; i++) {
        Player *e = players[i];
        if (e && e->team == 1) {
            Vec3 q;
            e->body->GetPosition(&q);
            Vec3 d = q - p;
            if (SqrtF(d.x * d.x + d.y * d.y + d.z * d.z) < 30.0f && e->vf197(arg))
                n++;
        }
    }
    return n > 1;
}

// ---------------------------------------------------------------------------
// Gen_00d77f38 slot 19: the entry and weight for one of five kinds (ids 0x180, 0x271-0x274).
// The final test can only fire for a NaN-free weight that is both < 0 and > 1, i.e. never: the
// game's clamp is broken this way.

// (near, parked: identical to the game, 95 of 95 instructions with address operands masked, but not
// recordable: the switch's jump table follows the final ret at 00461128, after `lea ecx,[ecx]`, so the
// size rule's tail check sees no padding)
// 00460fd0 341 ?vf19@Gen_00d77f38@@ Gen_00d77f38::vf19
void Gen_00d77f38::vf19(int kind, LookupOut *out)
{
    switch (kind) {
    case 0:
        out->id = 0x180;
        out->info = table->Find(0x180);
        out->weight = MapRange(1.0f, unk_4c, 0.0f, 1.0f, slotA.v.x);
        break;
    case 1:
        out->id = 0x271;
        out->info = table->Find(0x271);
        out->weight = unk_44;
        break;
    case 2:
        out->id = 0x272;
        out->info = table->Find(0x272);
        out->weight = slotB.v.x;
        break;
    case 3:
        out->id = 0x274;
        out->info = table->Find(0x274);
        out->weight = slotB.v.z;
        break;
    case 4:
        out->id = 0x273;
        out->info = table->Find(0x273);
        out->weight = slotB.v.w;
        break;
    default:
        out->weight = 0.0f;
        out->info = table->Find(0);
        break;
    }
    if (out->info)
        out->value = out->info->Evaluate(0.0f);
    if (kind > 0)
        out->weight *= slotA.v.x;
    if (out->weight < 0.0f && out->weight > 1.0f)
        out->weight = 1.0f;
}

// ---------------------------------------------------------------------------
// Harness.

Gen_00d79e18 *volatile g_b16Gen;
Player *volatile g_b16Player;
volatile int g_b16Sink;
Gen_00d77f38 *volatile g_b16Gen77;
LookupOut *volatile g_b16Out;

void LTCG_ROOTS_batch16_gl()
{
    g_b16Sink = g_b16Gen->Gen_00d79e18::vf76(g_b16Player, g_b16Sink);
    g_b16Gen77->Gen_00d77f38::vf19(g_b16Sink, g_b16Out);
}
