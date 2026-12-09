// Batch 1: ten small non-LTCG Saber functions (40 bytes each).
// Class and field names are placeholders until the real ones are known.
#include "types/FlagOwner.h"
#include "types/Random.h"
#include "types/SlotTable.h"
#include "types/NetSocket.h"
#include "types/GameGlobals.h"
#include "types/Stamped.h"

#include "win32_api.h"

// ---------------------------------------------------------------------------
// 005c8880 / 005c88b0: set or clear bit 1 of a 64-bit flag word at +0x18 of a child object.

// @match 005c8880 40 ?ClearFlag2@FlagOwner@@ FlagOwner::ClearFlag2
void FlagOwner::ClearFlag2()
{
    FlagObj *o = obj;
    if (o->Check())
        o->flags &= ~(unsigned __int64)2;
}

// @match 005c88b0 40 ?SetFlag2@FlagOwner@@ FlagOwner::SetFlag2
void FlagOwner::SetFlag2()
{
    FlagObj *o = obj;
    if (!o->Check())
        o->flags |= 2;
}

// ---------------------------------------------------------------------------
// 00623280: linear congruential generator returning a double in [0, 1).

// @match 00623280 40 ?Next@Random@@ Random::Next
double Random::Next()
{
    seed = seed * 0x343fd + 0x269ec3;
    return seed * (1.0 / 4294967296.0);
}

// ---------------------------------------------------------------------------
// 006233b0 (batch16): a uniform point in a triangle as two barycentric weights; pairs past
// the diagonal are folded back (Next inlined twice, as in the game's module).

// @match 006233b0 173 ?NextBarycentric@Random@@ Random::NextBarycentric
void Random::NextBarycentric(float *a, float *b)
{
    float v;
    float u = (float)Next();
    v = (float)Next();
    if (1.0f >= u + v) {
        *a = u;
        *b = v;
    } else {
        *a = 1.0f - v;
        *b = 1.0f - u;
    }
}

// ---------------------------------------------------------------------------
// 00768390: look up a slot's record index and return a value from that record's entity.

// @match 00768390 40 ?GetSlotValue@SlotTable@@ SlotTable::GetSlotValue
int SlotTable::GetSlotValue(int i)
{
    int r = slots[i].record;
    if (r < 0)
        return -1;
    return records[r].entity->value;
}

// ---------------------------------------------------------------------------
// 007b1c90: close the current socket and reset its state.

NetSocket *GetNetSocket();    // 007b1150

// @match 007b1c90 40 ?CloseNetSocket@@ CloseNetSocket
void CloseNetSocket()
{
    NetSocket *n = GetNetSocket();
    if (n) {
        if (n->s != -1)
            closesocket(n->s);
        n->s = -1;
        n->state = 4;
    }
}

// ---------------------------------------------------------------------------
// 007c8c00 / 007c8e20 / 007c9030 / 007c9220: stamp the current time, copy a value from
// the argument and change one bit of a 64-bit flag word.

extern GameGlobals *g_game;   // 01095cb8

// @match 007c8c00 40 ?Set01000000@Stamped@@ Stamped::Set01000000
void Stamped::Set01000000(StampArg *a)
{
    time = g_game->time;
    value = a->value;
    flags |= 0x1000000;
}

// @match 007c8e20 40 ?Clear80000000@Stamped@@ Stamped::Clear80000000
void Stamped::Clear80000000(StampArg *a)
{
    time = g_game->time;
    value = a->value;
    flags &= ~(unsigned __int64)0x80000000;
}

// @match 007c9030 40 ?Set02000000@Stamped@@ Stamped::Set02000000
void Stamped::Set02000000(StampArg *a)
{
    time = g_game->time;
    value = a->value;
    flags |= 0x2000000;
}

// @match 007c9220 40 ?Set04000000@Stamped@@ Stamped::Set04000000
void Stamped::Set04000000(StampArg *a)
{
    time = g_game->time;
    value = a->value;
    flags |= 0x4000000;
}

// ---------------------------------------------------------------------------
// 007e4f60: high-resolution counter, falling back to timeGetTime.

// @match 007e4f60 40 ?GetTimerTicks@@ GetTimerTicks
__int64 GetTimerTicks()
{
    LARGE_INTEGER t;
    if (QueryPerformanceCounter(&t))
        return t.QuadPart;
    return timeGetTime();
}

// ---------------------------------------------------------------------------
// 00624070 (batch20): one of four values, each with chance 1/4 (g_random.Next inlined, so it
// lives in this file with Next).

extern Random g_random;                         // 01096c68

// @match 00624070 118 ?RandomPick4@@ RandomPick4
int __stdcall RandomPick4(int a, int b, int c, int d)
{
    float r = (float)g_random.Next();
    if (r < 0.25f)
        return a;
    if (r < 0.5f)
        return b;
    if (r < 0.75f)
        return c;
    return d;
}
