// Batch 3, LTCG part: built by tools/ltcgbuild.bat, checked by the LTCG check tool.
// Names are placeholders.
#include <string.h>

// ---------------------------------------------------------------------------
// 0058a930: binary search of a name-sorted array of entries (this in eax, key in ecx).

struct Named {
    char pad[0x0c];
    char name[1];                               // +0x0c
};

struct Entry {
    int unk00;
    Named *named;                               // +0x04
    char pad08[0x10 - 0x08];
    int order;                                  // +0x10
    int priority;                               // +0x14
    unsigned int flags;                         // +0x18, bit 0: enabled
};

struct EntryArray {
    Entry **data;
    int count;                                  // +0x04
    int Find(Named *const &key) const;
};

// @match 0058a930 129 ?Find@EntryArray@@ EntryArray::Find
int EntryArray::Find(Named *const &key) const
{
    int lo = 0;
    int hi = count;
    while (lo != hi) {
        int mid = (hi + lo) >> 1;
        int c = strcmp(data[mid]->named->name, key->name);
        if (c > 0)
            hi = mid;
        else if (c < 0)
            lo = mid + 1;
        else
            return mid;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 00589fa0: choose the enabled entry with the highest priority (then order);
// start from the current one, or from the entry named by the key.

struct EntrySet {
    char pad[0x6c];
    EntryArray entries;                         // +0x6c
    int unk74;
    Named *key;                                 // +0x78
};

struct EntryUser {
    char pad[0x78];
    EntrySet *set;                              // +0x78
    char pad7c[0xa8 - 0x7c];
    int current;                                // +0xa8
    int PickBest();
};

// @match 00589fa0 147 ?PickBest@EntryUser@@ EntryUser::PickBest
int EntryUser::PickBest()
{
    EntrySet *s = set;
    EntryArray &arr = s->entries;
    Entry **data = arr.data;
    int best = (data[current]->flags & 1) ? current : arr.Find(s->key);
    int n = arr.count;
    for (int i = 0; i < n; i++) {
        Entry *e = data[i];
        if (!(e->flags & 1))
            continue;
        Entry *b = data[best];
        int p = e->priority;
        if (p > b->priority)
            best = i;
        else if (p == b->priority && e->order > b->order)
            best = i;
    }
    return best;
}

// ---- definitions the link needs (not part of the comparison) ----

typedef int (EntryUser::*FnPick)();
volatile FnPick g_rootPickBest = &EntryUser::PickBest;

void LTCG_ROOTS_batch3a()
{
    (((EntryUser *)0)->*g_rootPickBest)();
}
