// Batch 5, part A: more small functions the tracker had marked ltcg (/GL, /LTCG).
// Names are placeholders. One attempt each.
#include "../types/Keyframe.h"
#include "../types/StatePair.h"
#include "../types/Inventory.h"
#include "../types/Meter.h"
#include "../types/ListView.h"
#include "../types/LVFINDINFOA.h"
#include "../types/Opener.h"
#include "../types/PeerSession.h"
#include "../types/Cursor.h"
#include "../types/BoundsSource.h"
#include "../types/Dispatcher.h"
#include "../types/TeamId.h"
#include "../types/Body.h"
#include "../win32_api.h"
#include "../types/vidRENDERER.h"

// The VS2005 install has no Platform SDK import libraries. These two are generated
// with lib /def outside the repo (see AGENTS.md, files outside the repo).
#pragma comment(lib, "C:/timeshift-work/libs/sdk/user32.lib")
#pragma comment(lib, "C:/timeshift-work/libs/sdk/winmm.lib")

int __stdcall CanAccept(Item *it);              // 0088b180 (nogl_stubs.cpp)

// ---------------------------------------------------------------------------
// 0054be90 / 00577ba0: assignment: the base part, then two members.

// @match 0054be90 30 ?Assign@Keyframe@@ Keyframe::Assign
void Keyframe::Assign(const Keyframe &o)
{
    CopyBase::Assign(o);
    t0 = o.t0;
    t1 = o.t1;
}

// @match 00577ba0 40 ?Assign@StatePair@@ StatePair::Assign
void StatePair::Assign(const StatePair &o)
{
    StateBase::Assign(o);
    a = o.a;
    b = o.b;
}

// ---------------------------------------------------------------------------
// 00566ae0: add the item when it is accepted.

// @match 00566ae0 40 ?TryAdd@Inventory@@ Inventory::TryAdd
int Inventory::TryAdd(Item *it)
{
    if (!CanAccept(it))
        return 0;
    Insert(it);
    return 1;
}

// ---------------------------------------------------------------------------
// 00585a20: copy the level into the gauge unless flag 0x400000 is set (this in esi).

// @match 00585a20 40 ?Update@Meter@@ Meter::Update
void Meter::Update()
{
    if (!(g_gameFlags & 0x400000))
        gauge.SetLevel(GetLevel());
}

// ---------------------------------------------------------------------------
// 00754420: index of the list-view item whose lParam is `param` (LVM_FINDITEMA).

enum { LVFI_PARAM = 0x0001, LVM_FINDITEMA = 0x100d };

// @match 00754420 40 ?FindByParam@ListView@@ ListView::FindByParam
int ListView::FindByParam(long param) const
{
    LVFINDINFOA fi;
    fi.flags = LVFI_PARAM;
    fi.lParam = param;
    return SendMessageA(hwnd, LVM_FINDITEMA, (unsigned int)-1, (long)&fi);
}

// ---------------------------------------------------------------------------
// 00765f30: open unless blocked; on success clear flag 0x20000000.

// @match 00765f30 40 ?TryOpen@Opener@@ Opener::TryOpen
int Opener::TryOpen(int a, int b)
{
    if (!(flags & 0x2111000) && Open(a, b)) {
        flags &= ~0x20000000;
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 00768760: reset the peers and restart the clock.

// @match 00768760 40 ?Restart@PeerSession@@ PeerSession::Restart
void PeerSession::Restart()
{
    peers.Reset();
    startTime = timeGetTime();
    elapsed = 0;
}

// ---------------------------------------------------------------------------
// 0077d390: step the cursor back to a key frame (cursor in edx).

extern vidRENDERER *g_vidRenderer;              // 010363ec, the renderer (nogl/vid_pass_stubs.cpp)
int IsKeyFrame(int pos);                        // 007789f0
extern int g_keyFloor;                          // stand-in state for IsKeyFrame

// @match 0077d390 49 ?SeekKeyFrame@@ SeekKeyFrame
void SeekKeyFrame(Cursor *c)
{
    if (g_vidRenderer) {
        while (!IsKeyFrame(c->pos))
            c->pos--;
    }
}

// ---------------------------------------------------------------------------
// 00780b10: returns a Quad16 that is never filled in (the local is copied out as is).

// @match 00780b10 40 ?GetBounds@BoundsSource@@ BoundsSource::GetBounds
Quad16 BoundsSource::GetBounds() const
{
    Quad16 q;
    return q;
}

// ---------------------------------------------------------------------------
// 007ad3e0: forward to the handler with the kind's name.

// @match 007ad3e0 40 ?Dispatch@Dispatcher@@ Dispatcher::Dispatch
int Dispatcher::Dispatch(int a0, char kind, int a2, int a3, int a4)
{
    return Handle(a0, names[kind], a2, a3, a4);
}

// ---------------------------------------------------------------------------
// 007bfb90: is the pawn on the team its own id names?

// @match 007bfb90 40 ?IsOwnTeam@@ IsOwnTeam
int __stdcall IsOwnTeam(Pawn *p)
{
    TeamId id(p);
    return p->state->team->id == id.id;
}

// ---------------------------------------------------------------------------
// 008563a0: 1 without a body, else the test on the body's position.

int IsInside(const Vec3 &p);                    // 008563d0

// @match 008563a0 40 ?CheckBody@@ CheckBody
int CheckBody(Body *b)
{
    if (!b)
        return 1;
    Vec3 p;
    b->GetPosition(&p);
    return IsInside(p);
}

// ---- definitions the link needs (not part of the comparison) ----
// Stand-in bodies for the /GL helpers (not compared).
void CopyBase::Assign(const CopyBase &o)
{
    for (int i = 0; i < 16; i++)
        unk_00[i] = o.unk_00[i] + i;
}

void StateBase::Assign(const StateBase &o)
{
    for (int i = 0; i < 145; i += 3)
        unk_00[i] = o.unk_00[i] ^ i;
}

void Inventory::Insert(Item *it)
{
    for (int i = 0; i < count; i++)
        if (items[i] == it)
            return;
    items[count++] = it;
    for (int i = count - 1; i > 0 && items[i]->unk_00[0] < items[i - 1]->unk_00[0]; i--) {
        Item *t = items[i];
        items[i] = items[i - 1];
        items[i - 1] = t;
    }
}

void Gauge::SetLevel(float f)
{
    if (f < 0.0f)
        f = 0.0f;
    if (f > 1.0f)
        f = 1.0f;
    target = f;
    if (level > f)
        level = f;
}

void PeerTable::Reset()
{
    for (int i = 0; i < 942; i += 7)
        unk_00[i] = -1;
    unk_00[1] = 0;
}

int IsKeyFrame(int pos)
{
    return (pos & 15) == 0 || pos < 0 || g_keyFloor > pos;
}

TeamId::TeamId(Pawn *p)
{
    id = p ? (unsigned char)p->unk_00[3] : 0;
    if (p && p->state)
        id ^= (unsigned char)p->state->unk_00[1];
}

int IsInside(const Vec3 &p)
{
    return p.x > -1000.0f && p.x < 1000.0f && p.y > -1000.0f && p.y < 1000.0f && p.z > -10.0f;
}

float Meter::GetLevel() { return 0.0f; }
int Opener::Open(int a, int b) { return a + b; }
int Dispatcher::Handle(int a0, int name, int a2, int a3, int a4) { return a0 + name + a2 + a3 + a4; }
int g_keyFloor;                                 // stand-in state for IsKeyFrame (not a game address)
unsigned int g_gameFlags;

Keyframe *volatile g_5cKey[2];
StatePair *volatile g_5cState[2];
Meter *volatile g_5cMeter;
ListView *volatile g_5cList;
Opener *volatile g_5cOpener;
PeerSession *volatile g_5cPeers;
Cursor *volatile g_5cCursor;
Body *volatile g_5cBody;
volatile int g_5cInt;

typedef int (Inventory::*FnTryAdd)(Item *);
typedef Quad16 (BoundsSource::*FnBounds)() const;
typedef int (Dispatcher::*FnDispatch)(int, char, int, int, int);
typedef int (__stdcall *FnOwnTeam)(Pawn *);
volatile FnTryAdd g_5cTryAdd = &Inventory::TryAdd;
volatile FnBounds g_5cBounds = &BoundsSource::GetBounds;
volatile FnDispatch g_5cDispatch = &Dispatcher::Dispatch;
volatile FnOwnTeam g_5cOwnTeam = &IsOwnTeam;
Inventory *volatile g_5cInv;
BoundsSource *volatile g_5cSrc;
Dispatcher *volatile g_5cDisp;
Item *volatile g_5cItem;
Pawn *volatile g_5cPawn;

static void Batch5cUseA()
{
    g_5cKey[0]->Assign(*g_5cKey[1]);
    g_5cState[0]->Assign(*g_5cState[1]);
    g_5cMeter->Update();
    g_5cInt = g_5cList->FindByParam(g_5cInt);
    g_5cInt = g_5cOpener->TryOpen(g_5cInt, 1);
    g_5cPeers->Restart();
    SeekKeyFrame(g_5cCursor);
    g_5cInt = CheckBody(g_5cBody);
}

static void Batch5cUseB()
{
    g_5cKey[1]->Assign(*g_5cKey[0]);
    g_5cState[1]->Assign(*g_5cState[0]);
    g_5cMeter->Update();
    if (g_5cList->FindByParam(g_5cInt + 1) < 0)
        g_5cInt = g_5cOpener->TryOpen(2, g_5cInt);
    g_5cPeers->Restart();
    SeekKeyFrame(g_5cCursor);
    g_5cInt += CheckBody(g_5cBody);
}

typedef void (*FnUse5c)();
volatile FnUse5c g_5cUse[2] = { &Batch5cUseA, &Batch5cUseB };

void LTCG_ROOTS_batch5c()
{
    g_5cUse[0]();
    g_5cUse[1]();
    g_5cInt = (g_5cInv->*g_5cTryAdd)(g_5cItem);
    Quad16 q = (g_5cSrc->*g_5cBounds)();
    g_5cInt = q.a + (g_5cDisp->*g_5cDispatch)(1, 2, 3, 4, 5);
    g_5cInt = g_5cOwnTeam(g_5cPawn);
}
