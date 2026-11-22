// Batch 2: ten small non-LTCG Saber functions (40 bytes each, 0x910000-0x990000).
// Class and field names are placeholders until the real ones are known.

// ---------------------------------------------------------------------------
// 00910120: append -1 to an int array member and return its index.

struct IntArray {
    int *data;
    int count;                                  // +0x04
    void Insert(int index, const int *src, int n);   // 0046bba0
    void PushBack(const int &v) { Insert(count, &v, 1); }
};

struct IndexOwner {
    char pad[0x40];
    IntArray indices;                           // +0x40
    int AddEmpty();
};

// @match 00910120 40 ?AddEmpty@IndexOwner@@ IndexOwner::AddEmpty
int IndexOwner::AddEmpty()
{
    int v = -1;
    indices.PushBack(v);
    return indices.count - 1;
}

// ---------------------------------------------------------------------------
// 0092fdc0: constructor; the member at +0 registers itself (00402a90).

struct RegHandle {
    int h;
    void Register();                            // 00402a90
};

struct Tracker {
    RegHandle handle;   // +0x00
    int id;             // +0x04
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    Tracker();
};

// @match 0092fdc0 40 ??0Tracker@@ Tracker::Tracker
Tracker::Tracker()
{
    handle.h = 0;
    handle.Register();
    unk0c = 0;
    unk10 = 0;
    unk14 = 0;
    unk08 = 0;
    unk18 = 0;
    id = -1;
}

// ---------------------------------------------------------------------------
// 009335f0: copy a value and notify through a virtual call unless locked.

struct ValueSrc {
    int unk0;
    int value;                                  // +0x04
};

struct ValueSink {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void OnValue(int v);                // vtable +0x18
    int value;                                  // +0x04
    char pad[0x18 - 8];
    int suppress;                               // +0x18
    unsigned f0 : 1, f1 : 1, f2 : 1, f3 : 1, locked : 1;   // +0x1c
    bool IsLocked() const { return locked; }
    void SetFrom(const ValueSrc *src);
};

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

struct Range {
    int unk0;
    int start;                                  // +0x04
    int end;                                    // +0x08
    char pad[0x1c - 0x0c];
    unsigned f0 : 1, keep : 1;                  // +0x1c
    void Clear();                               // 009350e0
    void Reset();
};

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

struct Elem48 {
    char d[48];
};

struct Elem48Array {
    Elem48 *data;
    int count;                                  // +0x04
    void Insert(int index, const Elem48 *src, int n);    // 00939500
    Elem48 *Add(const Elem48 *e);
};

// @match 00939640 40 ?Add@Elem48Array@@ Elem48Array::Add
Elem48 *Elem48Array::Add(const Elem48 *e)
{
    Insert(count, e, 1);
    return &data[count - 1];
}

// ---------------------------------------------------------------------------
// 0093ee30: clear the pending id and forward to the target's virtual handler.

struct EventTarget {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Handle(int src, int ctx, int arg);   // vtable +0x10
};
extern int g_eventContext;                      // 00ed07dc

struct EventLink {
    int unk0;
    EventTarget *target;                        // +0x04
    int source;                                 // +0x08
    int unk0c;
    int pending;                                // +0x10
    void Fire(int arg);
};

// @match 0093ee30 40 ?Fire@EventLink@@ EventLink::Fire
void EventLink::Fire(int arg)
{
    pending = -1;
    target->Handle(source, g_eventContext, arg);
}

// ---------------------------------------------------------------------------
// 00949300: remove an item's id from a set and clear its "registered" flag.

struct SetItem {
    char pad[0x0c];
    unsigned flags;                             // +0x0c
    char pad2[0x18 - 0x10];
    int id;                                     // +0x18
};

struct IdSet {
    void Remove(const int &id);                 // 009491b0
};

struct ItemRegistry {
    char pad[0x10];
    IdSet ids;                                  // +0x10
    void Unregister(SetItem *item);
};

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

struct LookupInfo {
    char pad[0x80];
    int state;                                  // +0x80
};

struct LookupTable {
    LookupInfo *Find(int key);                  // 00951560
};

struct LookupUser {
    int unk0;
    LookupTable *table;                         // +0x04
    int enabled;                                // +0x08
    char pad[0x1c - 0x0c];
    int key;                                    // +0x1c
    int IsActive();
};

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

struct Cell6 {
    short a, b, c;
};

struct Grid6 {
    int unk0;
    Cell6 *cells;                               // +0x04
    int unk8, unkc;
    int width;                                  // +0x10
    void Set(int x, int y, const Cell6 &v);
};

// @match 0097eb50 40 ?Set@Grid6@@ Grid6::Set
void Grid6::Set(int x, int y, const Cell6 &v)
{
    cells[y * width + x] = v;
}

// ---------------------------------------------------------------------------
// 009849a0: free the resource handle held by the attached object.

extern "C" void FreeResourceHandle(int h);      // 007e4700 (cdecl)

struct ResHolder {
    char pad[0xa4];
    int handle;                                 // +0xa4
};

struct ResUser {
    char pad[0x28];
    ResHolder *res;                             // +0x28
    void ReleaseHandle();
};

// @match 009849a0 40 ?ReleaseHandle@ResUser@@ ResUser::ReleaseHandle
void ResUser::ReleaseHandle()
{
    if (res) {
        FreeResourceHandle(res->handle);
        res->handle = 0;
    }
}
