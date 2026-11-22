// Batch 3, LTCG part b: built by tools/ltcgbuild.bat, checked by the LTCG check tool.
// Names are placeholders.
#include <string.h>

// ---------------------------------------------------------------------------
// 005adca0: compare two 16-byte ids (whole-program convention: ids in ecx and eax).

struct Id16 {
    unsigned char b[16];
};

// @match 005adca0 148 ?SameId@@ SameId
int SameId(const Id16 &a, const Id16 &b)
{
    return memcmp(&a, &b, sizeof(Id16)) == 0;
}

// ---------------------------------------------------------------------------
// 00607960: is the id in either of the owner's two slot lists?

struct IdSlot {
    int unk00;
    Id16 id;                                    // +0x04
    int unk14;
};

struct IdSlotArray {
    IdSlot *data;
    int count;                                  // +0x04
    int capacity;                               // +0x08
};

struct IdOwner {
    char pad[0x164];
    IdSlotArray listA;                          // +0x164
    IdSlotArray listB;                          // +0x170
};

// @match 00607960 126 ?HasId@@ HasId
int __stdcall HasId(const IdOwner *o, const Id16 &id)
{
    int i;
    for (i = 0; i < o->listA.count; i++)
        if (SameId(id, o->listA.data[i].id))
            return 1;
    for (i = 0; i < o->listB.count; i++)
        if (SameId(id, o->listB.data[i].id))
            return 1;
    return 0;
}

// ---- definitions the link needs (not part of the comparison) ----

typedef int (__stdcall *FnHasId)(const IdOwner *, const Id16 &);
volatile FnHasId g_rootHasId = &HasId;

void LTCG_ROOTS_batch3b()
{
    Id16 id;
    g_rootHasId(0, id);
}
