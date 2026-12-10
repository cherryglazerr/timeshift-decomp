// Batch 25: functions of 100-400 bytes in plain modules, each started from tools\brief.py.
#include "ap_alloc.h"
#include "types/Rec1cSum.h"
#include "types/RecSetOwner.h"
#include "types/NodeListOwner.h"
#include "types/TableUser.h"
#include "types/TexSlotSet.h"

// @match 00973960 125 ?Set@Rec1cSum@@ Rec1cSum::Set
void Rec1cSum::Set(const Rec1c &r)
{
    Rec1c::operator=(r);
    L *m = r.mesh;
    sum38 = m->p->q->streamTable->At(r.stream).unk_38;
    sum3c = m->p->q->streamTable->At(r.stream).unk_3c;
    count = 1;
}

// (near, parked; scratch builds only) the game walks the chain once but reloads the table's
// count and items for the second At and adds both sums at the end; cl shares the loads (a
// table local, value locals, the if/else At and direct += were tried).
// 009713c0 101 Rec1cSum::Add
void Rec1cSum::Add(const Rec1c &r)
{
    const vidSTREAM_TABLE *t = r.mesh->p->q->streamTable;
    int a = t->At(r.stream).unk_38;
    int b = t->At(r.stream).unk_3c;
    sum38 += a;
    sum3c += b;
    count++;
}

// @match 009519c0 108 ?Use@RecSetOwner@@ RecSetOwner::Use
void RecSetOwner::Use(PackedRecSrc *src)
{
    if (recSet == 0)
        recSet = new (0, 0) PackedRecSet;
    recSet->Use(src);
}

// @match 009b8760 141 ?Remove@NodeList@@ NodeList::Remove
ListNode *NodeList::Remove(ListIter it)
{
    ListNode *node = it.p;
    ListNode *n = node->Next();
    ListNode *p = node->Prev();
    if (n == 0) {
        last = p;
        if (p)
            p->next = 0;
    } else {
        n->prev = p;
    }
    if (p == 0) {
        first = n;
        if (n)
            n->prev = 0;
    } else {
        p->next = n;
    }
    node->next = 0;
    node->prev = 0;
    count--;
    return node;
}

// @match 009b8b20 102 ?Clear@NodeListOwner@@ NodeListOwner::Clear
// The iterator copy passed to Remove is the game's extra `mov eax, edi`; a plain node pointer
// lets cl pass the same register it deletes.
void NodeListOwner::Clear()
{
    ListIter it(list.last);
    while (it.p) {
        ListNode *node = it.p;
        ListIter cur = it;
        it.p = node->Prev();
        list.Remove(cur);
        delete node;
    }
}

// @match 00962140 114 ?FindPoint@TableUser@@ TableUser::FindPoint
// A `return 1` inside the loop (not a break) keeps esi saved at entry and one shared exit.
int TableUser::FindPoint(Vec3 *out)
{
    *out = g_baseDir;
    int i = table->Count(0);
    while (--i >= 0) {
        TableObj *o = table->Get(0, i);
        if (o && o->vf10() && o->vf26(out))
            return 1;
    }
    return 1;
}

// @match 0093cea0 134 ?MarkTextures@TexSlotSet@@ TexSlotSet::MarkTextures
inline void MarkTex(txmTEXTURE *t)
{
    if (t)
        t->flags.Set(0x800);
}

void TexSlotSet::MarkTextures()
{
    MarkTex(texA);
    MarkTex(texB);
    switch (kind) {
    case 0:
        MarkTex(slots[0]);
        MarkTex(slots[1]);
        MarkTex(slots[2]);
        MarkTex(slots[3]);
        MarkTex(slots[4]);
        MarkTex(slots[5]);
        MarkTex(slots[6]);
        break;
    case 1:
        MarkTex(slots[1]);
        MarkTex(slots[2]);
        break;
    case 4:
        MarkTex(slots[0]);
        break;
    }
}

// (near, parked; scratch builds only) the loop shape matches (child test, rotated sift loop);
// the game keeps the index in ebx and the value in edx, cl the other way round (a hole local and
// reference compares were tried).
// 00762890 109 HeapSiftDown
inline int CmpDesc(unsigned int x, unsigned int y)
{
    if (x > y)
        return -1;
    return x < y;
}

void __fastcall HeapSiftDown(unsigned int *a, int i, int n)
{
    unsigned int v = a[i];
    int c = 2 * i;
    if (c < n && CmpDesc(a[c + 1], a[c]) < 0)
        c++;
    while (c <= n && CmpDesc(a[c], v) < 0) {
        a[i] = a[c];
        i = c;
        c = 2 * c;
        if (c < n && CmpDesc(a[c + 1], a[c]) < 0)
            c++;
    }
    a[i] = v;
}
