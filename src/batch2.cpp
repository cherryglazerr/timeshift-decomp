// Batch 2: ten small non-LTCG Saber functions (40 bytes each, 0x910000-0x990000).
// Class and field names are placeholders until the real ones are known.
#include "types/IndexOwner.h"
#include "types/Tracker.h"
#include "types/ValueSink.h"
#include "types/Range.h"
#include "types/Elem48Array.h"
#include "types/EventLink.h"
#include "types/ItemRegistry.h"
#include "types/LookupUser.h"
#include "types/Grid6.h"
#include "types/ResUser.h"

// ---------------------------------------------------------------------------
// 00910120: append -1 to an int array member and return its index.

// @match 00910120 40 ?AddEmpty@IndexOwner@@ IndexOwner::AddEmpty
int IndexOwner::AddEmpty()
{
    int v = -1;
    indices.PushBack(v);
    return indices.count - 1;
}

// ---------------------------------------------------------------------------
// 0092fdc0: constructor; the member at +0 registers itself (00402a90).

// @match 0092fdc0 40 ??0Tracker@@ Tracker::Tracker
Tracker::Tracker()
{
    handle.rep = 0;
    handle.Register();
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_08 = 0;
    unk_18 = 0;
    id = -1;
}

// ---------------------------------------------------------------------------
// 009335f0: copy a value and notify through a virtual call unless locked.

// @match 009335f0 40 ?SetFrom@ValueSink@@ ValueSink::SetFrom
void ValueSink::SetFrom(const ValueSrc *src)
{
    if (IsLocked())
        return;
    value = src->value;
    if (suppress == 0)
        OnValue(value);
}

// ---------------------------------------------------------------------------
// 00935760: reset, keeping two fields when bit 1 of the flags is set.

// @match 00935760 40 ?Reset@Range@@ Range::Reset
void Range::Reset()
{
    int e = end;
    int s = start;
    int k = keep;
    Clear();
    if (k) {
        end = e;
        start = s;
    }
}

// ---------------------------------------------------------------------------
// 00939640: append one 48-byte element and return a pointer to it.

// @match 00939640 40 ?Add@Elem48Array@@ Elem48Array::Add
Elem48 *Elem48Array::Add(const Elem48 *e)
{
    Insert(count, e, 1);
    return &data[count - 1];
}

// ---------------------------------------------------------------------------
// 0093ee30: clear the pending id and forward to the target's virtual handler.

extern int g_eventContext;                      // 00ed07dc

// @match 0093ee30 40 ?Fire@EventLink@@ EventLink::Fire
void EventLink::Fire(int arg)
{
    pending = -1;
    target->Handle(source, g_eventContext, arg);
}

// ---------------------------------------------------------------------------
// 00949300: remove an item's id from a set and clear its "registered" flag.

// @match 00949300 40 ?Unregister@ItemRegistry@@ ItemRegistry::Unregister
void ItemRegistry::Unregister(SetItem *item)
{
    if (item->id < 0)
        return;
    int id = item->id;
    ids.Remove(id);
    item->flags &= ~0x100;
}

// ---------------------------------------------------------------------------
// 0096f740: is the looked-up entry present and not in state 2?

// @match 0096f740 40 ?IsActive@LookupUser@@ LookupUser::IsActive
int LookupUser::IsActive()
{
    if (enabled) {
        LookupInfo *info = table->Find(key);
        if (info && info->state != 2)
            return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0097eb50: store a 6-byte cell in a 2D grid.

// @match 0097eb50 40 ?Set@Grid6@@ Grid6::Set
void Grid6::Set(int x, int y, const Cell6 &v)
{
    cells[y * width + x] = v;
}

// ---------------------------------------------------------------------------
// 009849a0: free the resource handle held by the attached object.

extern "C" void FreeResourceHandle(int h);      // 007e4700 (cdecl)

// @match 009849a0 40 ?ReleaseHandle@ResUser@@ ResUser::ReleaseHandle
void ResUser::ReleaseHandle()
{
    if (res) {
        FreeResourceHandle(res->handle);
        res->handle = 0;
    }
}
