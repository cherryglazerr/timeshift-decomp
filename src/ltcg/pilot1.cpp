// LTCG pilot 1: a helper that receives `this` in eax, and its only two callers.
// Built by tools\ltcgbuild.bat (/GL + /LTCG), checked by tools\ltcgcheck.py.
// Names are placeholders.
// @flags /O2 /Ob1 /Oy /GS /Gy /arch:SSE /fp:fast
#include "../types/SlotStore.h"
#include "../types/Notifier.h"
#include "../types/OwnerA.h"
#include "../types/OwnerB.h"

// Polymorphic object owned by the slot table; slot 0 of its vtable is the
// scalar deleting destructor, so `delete p` becomes `p->vtbl[0](1)`.
// In the game LTCG kept DeleteAll out of line (its callers tail-jump to it). With the
// default /Ob2 our link inlines it into both callers. Built with /Ob1 (batch13 sweep),
// DeleteAll is not inlined: it is not declared inline, and under LTCG the callee module's
// /Ob setting decides (batch12). Batch1-4 tried /Ob1 on the callers only, which does not
// help. LTCG_NOT_INLINED is kept empty.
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
