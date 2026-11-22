// LTCG pilot 1: a helper that receives `this` in eax, and its only two callers.
// Built by tools\ltcgbuild.bat (/GL + /LTCG), checked by tools\ltcgcheck.py.
// Names are placeholders.
#include "../types/SlotStore.h"
#include "../types/Notifier.h"
#include "../types/OwnerA.h"
#include "../types/OwnerB.h"

// Polymorphic object owned by the slot table; slot 0 of its vtable is the
// scalar deleting destructor, so `delete p` becomes `p->vtbl[0](1)`.
// LTCG_NOT_INLINED stands in for a decision of the whole-program inliner. In the game,
// LTCG kept DeleteAll out of line (its callers tail-jump to it). In our 3-function
// program it inlines DeleteAll into both callers, even when DeleteAll is in its own .cpp
// or the callers are built with /Ob1. With the macro empty, DeleteAll still matches and
// the two callers do not. Probably not in the original source, so it is off by default.
// To reproduce the callers, define it as __declspec(noinline) on a line tagged
// "// HINT: <reason>"; everything in this file then records as matched_hint only.
#define LTCG_NOT_INLINED

// @match 00665c80 47 ?DeleteAll@SlotStore@@ SlotStore::DeleteAll
LTCG_NOT_INLINED void SlotStore::DeleteAll()
{
    for (int i = 0; i < 13; i++) {
        delete items[i];
        items[i] = 0;
    }
}

extern Notifier *g_notifier;  // 0109606c

// @match 00504b00 29 ?Shutdown@OwnerA@@ OwnerA::Shutdown
void OwnerA::Shutdown()
{
    if (g_notifier)
        g_notifier->Notify();
    store->DeleteAll();
}

// @match 0067ec90 29 ?Shutdown@OwnerB@@ OwnerB::Shutdown
void OwnerB::Shutdown()
{
    if (g_notifier)
        g_notifier->Notify();
    store->DeleteAll();
}

// ---- definitions the link needs (not part of the comparison) ----
SlotItem::~SlotItem() {}
void Notifier::Unk0() {}
void Notifier::Unk4() {}
void Notifier::Notify() {}
Notifier *g_notifier;

// The callers are reached the way the game reaches them (from code we do not have),
// so their address is taken; DeleteAll is only ever called directly.
typedef void (OwnerA::*FnA)();
typedef void (OwnerB::*FnB)();
volatile FnA g_ownerA = &OwnerA::Shutdown;
volatile FnB g_ownerB = &OwnerB::Shutdown;

void LTCG_ROOTS_pilot1()
{
    OwnerA a;
    OwnerB b;
    (a.*g_ownerA)();
    (b.*g_ownerB)();
}
