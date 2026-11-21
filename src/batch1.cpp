// Batch 1: ten small non-LTCG Saber functions (40 bytes each).
// Class and field names are placeholders until the real ones are known.

typedef unsigned long DWORD;
typedef union _LARGE_INTEGER { struct { DWORD LowPart; long HighPart; } u; __int64 QuadPart; } LARGE_INTEGER;
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER *count);
extern "C" __declspec(dllimport) DWORD __stdcall timeGetTime(void);
// Called through the linker thunk at 00a95e74 (jmp [00d115b8], a ws2_32 ordinal import).
extern "C" int __stdcall closesocket(int s);

// ---------------------------------------------------------------------------
// 005c8880 / 005c88b0: set or clear bit 1 of a 64-bit flag word at +0x18 of a child object.

struct FlagObj {
    char pad[0x18];
    unsigned __int64 flags;   // +0x18
    int Check();              // 007009e0
};

struct FlagOwner {
    char pad[0x128];
    FlagObj *obj;             // +0x128
    void ClearFlag2();
    void SetFlag2();
};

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

// ---------------------------------------------------------------------------
// 00768390: look up a slot's record index and return a value from that record's entity.

struct SlotEntity {
    char pad[0x240];
    int value;                // +0x240
};

struct Slot {                 // 0x5c bytes
    int unk0;
    int record;               // +0x04
    char pad[0x5c - 8];
};

struct Record {               // 0x6c bytes
    SlotEntity *entity;
    char pad[0x6c - 4];
};

struct SlotTable {
    Slot slots[32];           // +0x000
    char pad[0xb98 - 32 * 0x5c];
    Record records[1];        // +0xb98
    int GetSlotValue(int i);
};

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

struct NetSocket {
    int s;                    // +0x00
    int unk4, unk8, unkc;
    int state;                // +0x10
};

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

struct GameGlobals {
    char pad[0x964];
    int time;                 // +0x964
};
extern GameGlobals *g_game;   // 01095cb8

struct StampArg {
    char pad[0x14];
    int value;                // +0x14
};

struct Stamped {
    int unk0, unk4;
    unsigned __int64 flags;   // +0x08
    int unk10, unk14;
    int time;                 // +0x18
    int value;                // +0x1c
    void Set01000000(StampArg *a);
    void Clear80000000(StampArg *a);
    void Set02000000(StampArg *a);
    void Set04000000(StampArg *a);
};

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
