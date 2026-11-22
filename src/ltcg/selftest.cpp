// Harness self-test for tools\ltcgbuild.bat / tools\ltcgcheck.py.
// Two functions already matched without /GL (see src\batch1.cpp). Their address is
// taken, so LTCG must keep the standard convention, and they should still match.

struct Random {
    unsigned int seed;
    double Next();
};

// @match 00623280 40 ?Next@Random@@ Random::Next
double Random::Next()
{
    seed = seed * 0x343fd + 0x269ec3;
    return seed * (1.0 / 4294967296.0);
}

struct GameGlobals { char pad[0x964]; int time; };
GameGlobals *g_game;

struct StampArg { char pad[0x14]; int value; };

struct Stamped {
    int unk0, unk4;
    unsigned __int64 flags;   // +0x08
    int unk10, unk14;
    int time;                 // +0x18
    int value;                // +0x1c
    void Set01000000(StampArg *a);
};

// @match 007c8c00 40 ?Set01000000@Stamped@@ Stamped::Set01000000
void Stamped::Set01000000(StampArg *a)
{
    time = g_game->time;
    value = a->value;
    flags |= 0x1000000;
}

typedef double (Random::*NextFn)();
typedef void (Stamped::*StampFn)(StampArg *);
volatile NextFn g_next = &Random::Next;
volatile StampFn g_stamp = &Stamped::Set01000000;

void LTCG_ROOTS_selftest()
{
    Random r = { 1 };
    Stamped s;
    StampArg a;
    (r.*g_next)();
    (s.*g_stamp)(&a);
}
