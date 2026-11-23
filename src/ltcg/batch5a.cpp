// Batch 5, part A: small functions the tracker had marked ltcg (/GL, /LTCG).
// Names are placeholders. One attempt each.
#include "../types/LinkUser.h"
#include "../types/ItemTable.h"
#include "../types/ChannelSet.h"
#include "../types/UnitA.h"
#include "../types/UnitB.h"
#include "../types/UnitC.h"
#include "../types/HandlePair.h"
#include "../types/EventA.h"
#include "../types/EventB.h"
#include "../types/StatBlock.h"
#include "../types/SmallMsg.h"
#include "../types/TextMsg.h"

void __stdcall SendToChannel(int h, int a, int b);   // 0095f290 (nogl_stubs.cpp)

// ---------------------------------------------------------------------------
// 00404b20: the owner's link target, or 0 (this in eax).

// @match 00404b20 40 ?GetTarget@LinkUser@@ LinkUser::GetTarget
LinkTarget *LinkUser::GetTarget() const
{
    return owner->link.Get();
}

// ---------------------------------------------------------------------------
// 00519160: target of entry i, 0 past the end (index in eax).

// @match 00519160 30 ?Get@ItemTable@@ ItemTable::Get
LinkTarget *ItemTable::Get(int i) const
{
    if (i < count)
        return items[i].ref.Get();
    return 0;
}

// ---------------------------------------------------------------------------
// 0046a0b0: forward a, b to channel i when it is open (index in eax).

// @match 0046a0b0 30 ?Send@ChannelSet@@ ChannelSet::Send
void ChannelSet::Send(int i, int a, int b)
{
    int h = channels[i];
    if (h >= 0)
        SendToChannel(h, a, b);
}

// ---------------------------------------------------------------------------
// 004a4650 / 004aa170 / 004c1530: release the resource handle and clear the list.

// @match 004a4650 30 ?Shutdown@UnitA@@ UnitA::Shutdown
void UnitA::Shutdown()
{
    ReleaseResources();
}

// @match 004aa170 30 ?Shutdown@UnitB@@ UnitB::Shutdown
void UnitB::Shutdown()
{
    ReleaseResources();
}

// @match 004c1530 40 ?Shutdown@UnitC@@ UnitC::Shutdown
void UnitC::Shutdown()
{
    ReleaseResources();
    sub.Reset();
}

// 006a1450 (this in edi in the game), 63 bytes there.
void ResList::Clear()
{
    for (int i = 0; i < count; i++)
        ResOwner::ReleaseResource(items[i]);
    count = 0;
    unk_08[0] = 0;
}

// ---------------------------------------------------------------------------
// 00501f90: two self-registering handles (this in esi).

// @match 00501f90 30 ??0HandlePair@@ HandlePair::HandlePair
HandlePair::HandlePair()
{
    a.rep = 0;
    a.Register();
    b.rep = 0;
    b.Register();
}

// ---------------------------------------------------------------------------
// 004f3960 / 0054c5d0: event constructors (this in eax).

// @match 004f3960 40 ??0EventA@@ EventA::EventA
EventA::EventA(Body *t) : GameEvent(t, 0x10000)
{
}

// @match 0054c5d0 40 ??0EventB@@ EventB::EventB
EventB::EventB(const Player *p) : GameEvent(p->body, 0x10004)
{
}

// ---------------------------------------------------------------------------
// 00500140: clear three counters (this in eax; the game gives it an 8-aligned frame).

// @match 00500140 30 ?ResetCounts@StatBlock@@ StatBlock::ResetCounts
void StatBlock::ResetCounts()
{
    for (int i = 0; i < 3; i++)
        counts[i] = 0;
}

// ---------------------------------------------------------------------------
// 005ec3d0 / 006049c0: network message constructors (this in eax).

// @match 005ec3d0 40 ??0SmallMsg@@ SmallMsg::SmallMsg
SmallMsg::SmallMsg() : type(0), flags(0x40), size(0xffff), value(-1)
{
    type = g_smallMsgType;
    value = 12;
    size = sizeof(SmallMsg);
}

// @match 006049c0 40 ??0TextMsg@@ TextMsg::TextMsg
TextMsg::TextMsg() : type(0), flags(0x40), id(-1), unk_10c(0), unk_110(0)
{
    text[0] = 0;
    size = sizeof(TextMsg);
}

// ---- definitions the link needs (not part of the comparison) ----
void GameEvent::Dispatch() {}
void EventA::Dispatch() {}
void EventB::Dispatch() {}
unsigned char g_smallMsgType;

LinkUser *volatile g_5aLink;
ItemTable *volatile g_5aTable;
ChannelSet *volatile g_5aChannels;
StatBlock *volatile g_5aStats;
Body *volatile g_5aBody;
Player *volatile g_5aPlayer;
volatile int g_5aInt;
LinkTarget *volatile g_5aTarget;
GameEvent *volatile g_5aEvent;
SmallMsg *volatile g_5aSmall;
TextMsg *volatile g_5aText;

typedef void (UnitA::*FnUnitA)();
typedef void (UnitB::*FnUnitB)();
typedef void (UnitC::*FnUnitC)();
volatile FnUnitA g_5aUnitA = &UnitA::Shutdown;
volatile FnUnitB g_5aUnitB = &UnitB::Shutdown;
volatile FnUnitC g_5aUnitC = &UnitC::Shutdown;
UnitA *volatile g_5aUnitAObj;
UnitB *volatile g_5aUnitBObj;
UnitC *volatile g_5aUnitCObj;

// Several direct callers each, as in the game, so LTCG keeps the helpers out of line.
static void Batch5aUseA()
{
    g_5aTarget = g_5aLink->GetTarget();
    g_5aTarget = g_5aTable->Get(g_5aInt);
    g_5aChannels->Send(g_5aInt, 1, 2);
    g_5aStats->ResetCounts();
    g_5aEvent = new EventA(g_5aBody);
    g_5aEvent = new EventB(g_5aPlayer);
    g_5aSmall = new SmallMsg;
    g_5aText = new TextMsg;
    new HandlePair;
}

static void Batch5aUseB()
{
    if (g_5aLink->GetTarget() == 0)
        g_5aTarget = g_5aTable->Get(g_5aInt + 1);
    g_5aChannels->Send(g_5aInt + 1, g_5aInt, 3);
    g_5aStats->ResetCounts();
    g_5aEvent = new EventA(0);
    g_5aEvent = new EventB(g_5aPlayer);
    g_5aSmall = new SmallMsg;
    g_5aText = new TextMsg;
    new HandlePair;
}

static void Batch5aUseC()
{
    g_5aTarget = g_5aLink->GetTarget();
    g_5aTarget = g_5aTable->Get(2);
    g_5aChannels->Send(3, g_5aInt, g_5aInt);
    g_5aStats->ResetCounts();
    g_5aEvent = new EventA(g_5aBody);
    g_5aEvent = new EventB(g_5aPlayer);
    g_5aSmall = new SmallMsg;
    g_5aText = new TextMsg;
    new HandlePair;
}

typedef void (*FnUse)();
volatile FnUse g_5aUse[3] = { &Batch5aUseA, &Batch5aUseB, &Batch5aUseC };

void LTCG_ROOTS_batch5a()
{
    for (int i = 0; i < 3; i++)
        g_5aUse[i]();
    (g_5aUnitAObj->*g_5aUnitA)();
    (g_5aUnitBObj->*g_5aUnitB)();
    (g_5aUnitCObj->*g_5aUnitC)();
}
