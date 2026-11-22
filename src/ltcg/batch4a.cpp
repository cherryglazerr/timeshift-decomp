// Batch 4, whole-program functions (/GL, /LTCG). Names are placeholders.

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float f) const { return Vec3(x * f, y * f, z * f); }
    float Dot(const Vec3 &o) const { return z * o.z + y * o.y + x * o.x; }
};

void Normalize(Vec3 *v);                        // 00403e00 (nogl_stubs.cpp)
extern const Vec3 g_unitX;                      // 00ec0138
extern const Vec3 g_unitY;                      // 00ec0144

inline float FAbs(float f) { *(unsigned int *)&f &= 0x7fffffff; return f; }

// 00613ac0: a unit vector perpendicular to n: the base axis (Y, or X when n is
// close to the Y axis) with its component along n removed. n in eax, out in ecx.
// Near: identical to +0x6b, where the original loads n.y before n.z; with the
// temporary assigned whole the result also goes through the stack (240 bytes).
// @near 00613ac0 216 ?Perpendicular@@ Perpendicular
void Perpendicular(Vec3 *out, const Vec3 *n)
{
    Vec3 axis;
    if (FAbs(n->x) < 1e-6f && FAbs(n->z) < 1e-6f)
        axis = g_unitX;
    else
        axis = g_unitY;
    *out = axis - *n * n->Dot(axis);
    Normalize(out);
}

// ---------------------------------------------------------------------------
// 00850d40 / 0047eec0: a message of type 0x25 from a player becomes type 0x26 when a
// teammate of the sender stands within 30 units. The message arrives in edi.

float __stdcall SqrtF(float x);                 // 00403810 (nogl_stubs.cpp)

struct Body {
    void GetPosition(Vec3 *out);                // 0094c8e0 (nogl_stubs.cpp)
};

struct Player {
    char pad[0x1f0];
    int team;                                   // +0x1f0
    char pad1f4[0x230 - 0x1f4];
    Body *body;                                 // +0x230
};

struct PlayerList {
    char pad[0xfc];
    int count;                                  // +0xfc
    Player *items[32];                          // +0x100
    Player *Get(int i) const
    {
        if (i < 0 || i >= count)
            return 0;
        return items[i];
    }
};
extern PlayerList *g_players;                   // 01095b6c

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

struct GameMsg {
    int type;
    int unk04;
    PlayerRef sender;                           // +0x08
};

// @match 00850d40 281 ?TeammateNear@@ TeammateNear
int TeammateNear(const GameMsg *m)
{
    int n = 0;
    for (int i = 0; i < g_players->count; i++) {
        Player *pl = g_players->Get(i);
        if (!m->sender.Is(pl)) {
            int team = pl->team;
            Player *s = m->sender.Get();
            if (team != s->team)
                continue;
            Vec3 a, b;
            pl->body->GetPosition(&a);
            m->sender.Get()->body->GetPosition(&b);
            Vec3 d = b - a;
            if (SqrtF(d.x * d.x + d.y * d.y + d.z * d.z) < 30.0f)
                n++;
        }
    }
    return n > 0;
}

// @match 0047eec0 40 ?RemapMsg@@ RemapMsg
int &__stdcall RemapMsg(const GameMsg *m, int &type)
{
    int near = TeammateNear(m);
    if (m->type == 0x25 && near)
        type = 0x26;
    return type;
}

// ---- definitions the link needs (not part of the comparison) ----
extern const Vec3 g_unitX(1.0f, 0.0f, 0.0f);
extern const Vec3 g_unitY(0.0f, 1.0f, 0.0f);
PlayerList *g_players;

struct Batch4aRoots {
    Vec3 a, b, c, d;
    void Go();
};

void Batch4aRoots::Go()
{
    Perpendicular(&a, &b);
}

typedef int &(__stdcall *FnRemap)(const GameMsg *, int &);
volatile FnRemap g_rootRemap = &RemapMsg;

typedef void (Batch4aRoots::*FnBatch4a)();
volatile FnBatch4a g_rootBatch4a = &Batch4aRoots::Go;

void LTCG_ROOTS_batch4a()
{
    (((Batch4aRoots *)0)->*g_rootBatch4a)();
    int t = 0;
    g_rootRemap(0, t);
}
