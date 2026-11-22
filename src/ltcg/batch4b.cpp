// Batch 4, whole-program functions (/GL, /LTCG), 100-150 bytes. Names are placeholders.
#include <string.h>

// ---------------------------------------------------------------------------
// 00589540: playback mode from its name (string in esi), -1 when unknown.

static const char *PlayModeName(int mode)
{
    switch (mode) {
    case 0: return "slow";
    case 1: return "stop";
    case 2: return "reverse";
    }
    return "";
}

// @match 00589540 102 ?ParsePlayMode@@ ParsePlayMode
int ParsePlayMode(const char *s)
{
    for (int i = 0; i < 3; i++)
        if (strcmp(s, PlayModeName(i)) == 0)
            return i;
    return -1;
}

// ---------------------------------------------------------------------------
// 004e9ce0: three-way compare of a name key with a table entry (key in eax,
// entry in ecx): -1 when the entry sorts first, 1 when the key does, else 0.

struct NamedEntry {
    char pad[0xc];
    char name[32];                              // +0x0c
};

inline bool NameLess(const char *a, const char *b) { return strcmp(a, b) < 0; }

// @match 004e9ce0 126 ?CompareName@@ CompareName
int CompareName(const char *const &key, NamedEntry *const &e)
{
    if (NameLess(e->name, key))
        return -1;
    return NameLess(key, e->name);
}

// ---------------------------------------------------------------------------
// 0075e410: constructor (this in esi). The three 12-byte slots are built by the
// eh vector constructor iterator (ctor 0075e480, dtor 00414560).

struct Slot12 {
    int a, b, c;
    Slot12();
    ~Slot12();
};

struct Triple {
    int a, b, c;
    Triple() : a(0), b(0), c(0) {}
};

struct SlotOwner {
    int head;                                   // +0x00
    int unk04[5];                               // +0x04
    int tail;                                   // +0x18
    int unk1c[14];                              // +0x1c
    Slot12 slots[3];                            // +0x54
    Triple extra;                               // +0x78
    SlotOwner();
};

// Near (3 runs): identical except that the original brackets the body with
// push ecx / pop ecx (a reserved 4-byte slot, the batch3 wall). Not from a 4-byte
// struct temporary or an empty member destructor.
// @near 0075e410 104 ??0SlotOwner@@ SlotOwner::SlotOwner
SlotOwner::SlotOwner()
{
    head = 0;
    tail = 0;
    for (int i = 0; i < 5; i++)
        unk04[i] = 0;
    for (int i = 0; i < 14; i++)
        unk1c[i] = 0;
}

// ---------------------------------------------------------------------------
// 00689de0: reset to defaults (this in eax): three blocks from the default at
// 00ec8f34, three points at g_baseDir (01095f64), two zero floats.

struct Block28 { int v[7]; };
struct Vec3 { float x, y, z; };
extern Block28 g_block28Default;                // 00ec8f34
extern Vec3 g_baseDir;                          // 01095f64 (defined in batch3_sse.cpp)

struct BlockSet {
    Block28 blocks[3];                          // +0x00
    Vec3 pos[3];                                // +0x54
    float t0, t1;                               // +0x78
    void Reset();
};

// @match 00689de0 143 ?Reset@BlockSet@@ BlockSet::Reset
void BlockSet::Reset()
{
    blocks[0] = g_block28Default;
    blocks[1] = g_block28Default;
    blocks[2] = g_block28Default;
    pos[0] = g_baseDir;
    pos[1] = g_baseDir;
    pos[2] = g_baseDir;
    t0 = 0.0f;
    t1 = 0.0f;
}

// ---- definitions the link needs (not part of the comparison) ----
Slot12::Slot12() : a(0), b(0), c(0) {}
Slot12::~Slot12() { a = -1; }
Block28 g_block28Default;
// The game passes these globals around by address; without that LTCG proves that no
// pointer can reach them and drops the reloads in BlockSet::Reset.
Block28 *volatile g_block28DefaultRef = &g_block28Default;
Vec3 *volatile g_baseDirRef = &g_baseDir;

struct NamedTable {
    NamedEntry *items[8];
    int count;
};

struct Batch4bRoots {
    const char *mode;
    const char *key;
    NamedTable table;
    BlockSet set;
    void Go();
};

void Batch4bRoots::Go()
{
    if (ParsePlayMode(mode) == 2)
        mode = 0;
    int lo = 0;
    for (int i = 0; i < table.count; i++)
        if (CompareName(key, table.items[i]) < 0)
            lo = i;
    table.count = lo;
    SlotOwner *o = new SlotOwner;
    if (o)
        set.Reset();
}

typedef void (Batch4bRoots::*FnBatch4b)();
volatile FnBatch4b g_rootBatch4b = &Batch4bRoots::Go;

Batch4bRoots *volatile g_rootBatch4bObj;        // an object LTCG knows nothing about

void LTCG_ROOTS_batch4b()
{
    (g_rootBatch4bObj->*g_rootBatch4b)();
}
