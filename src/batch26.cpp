// Batch 26: functions of 100-400 bytes in plain modules, each started from tools\brief.py.
#include <stdlib.h>
#include "ap_alloc.h"
#include "types/NodeListOwner.h"
#include "types/ItemDoubleBuffer.h"
#include "types/IntList.h"
#include "types/BlockPool.h"
#include "types/BlockPool2.h"
#include "types/SmallNodeList.h"
#include "types/SmallNodeCursor.h"
#include "types/StrNodeList.h"
#include "types/L.h"
#include "types/IdGraph.h"
#include "types/FaceVerts.h"

// @match 009b8990 105 ?Take@NodeListOwner@@ NodeListOwner::Take
// Walk the cursor towards the head to the first node whose unk_14 and unk_18 are both <= 0;
// unlink it and hand it out.
int NodeListOwner::Take(ListNode **out)
{
    while (cursor) {
        if (cursor->unk_14 <= 0.0f && cursor->unk_18 <= 0) {
            *out = cursor;
            ListNode *cur = cursor;
            cursor = cur->Prev();
            list.Remove(ListIter(cur));
            pending--;
            return 1;
        }
        cursor = cursor->Prev();
    }
    return 0;
}

// (near, parked; scratch builds only) every instruction matches but the register roles (the
// game keeps this in ebx and the zero in ebp) and the cursor test (`cmp [this+0x10], edi` from
// memory, then a reload; cl loads it once). Both operand orders were tried.
// 009b8a00 177 NodeListOwner::RemoveKey
void NodeListOwner::RemoveKey(int key)
{
    ListIter it(list.last);
    while (it.p) {
        if (it.p->unk_00 == key) {
            if (it.p->unk_14 <= 0.0f)
                pending--;
            if (cursor == it.p)
                cursor = cursor->Prev();
            ListNode *node = it.p;
            ListIter cur = it;
            it.p = node->Prev();
            list.Remove(cur);
            delete node;
        } else {
            if (it.p->unk_04 == key)
                it.p->unk_04 = 0;
            it.p = it.p->Prev();
        }
    }
}

// @match 00947270 127 ?PushBack@IntList@@ IntList::PushBack
void IntList::PushBack(const int &v)
{
    count++;
    if (head == 0) {
        IntListNode *n = new (0, 0) IntListNode(v);
        tail = n;
        head = n;
    } else {
        tail->next = new (0, 0) IntListNode(v);
        tail->next->prev = tail;
        tail = tail->next;
    }
}

// @match 009b98b0 128 ?Reset@BlockPool@@ BlockPool::Reset
void BlockPool::Reset()
{
    while (chain) {
        BlockPoolLink *l = chain;
        chain = l->next;
        l->unk_00 = 0;
        l->next = 0;
    }
    for (int i = 0; i < blocks.count; i++)
        delete[] blocks.data[i];
    blocks.count = 0;
    blocks.Compact();
    unk_00 = 0;
}

// @match 00947f20 127 ?Reset@BlockPool2@@ BlockPool2::Reset
void BlockPool2::Reset()
{
    while (chain) {
        BlockPool2Link *l = chain;
        chain = l->next;
        l->unk_04 = 0;
        l->next = 0;
    }
    for (int i = 0; i < blocks.count; i++)
        delete[] blocks.data[i];
    blocks.count = 0;
    blocks.Compact();
    unk_00 = 0;
}

// @match 009477c0 131 ?Insert@SmallNodeList@@ SmallNodeList::Insert
SmallNodeIter SmallNodeList::Insert(SmallNode *node, SmallNodeIter before)
{
    if (last == 0) {
        node->next = 0;
        node->prev = 0;
        count++;
        last = node;
        first = node;
        return SmallNodeIter(node);
    }
    SmallNode *b = before.p;
    node->prev = b->Prev();
    node->next = b;
    b->prev = node;
    SmallNode *p = node->Prev();
    if (p == 0)
        first = node;
    else
        p->next = node;
    count++;
    return SmallNodeIter(node);
}

// @match 00947850 141 ?Remove@SmallNodeList@@ SmallNodeList::Remove
SmallNode *SmallNodeList::Remove(SmallNodeIter it)
{
    SmallNode *node = it.p;
    SmallNode *n = node->Next();
    SmallNode *p = node->Prev();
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

// @match 00947e90 106 ?Next@SmallNodeCursor@@ SmallNodeCursor::Next
SmallNodeCursor SmallNodeCursor::Next()
{
    node = node->Prev();
    if (node == 0) {
        if (bucket < g_smallBuckets.count - 1) {
            bucket++;
            node = g_smallBuckets.data[bucket].last;
        } else {
            bucket = -1;
            node = 0;
        }
    }
    return *this;
}

// @match 00974060 141 ?UnshareBufSet@L@@ L::UnshareBufSet
// Give this mesh its own QBufSet (copy-constructed by 009618a0) when bit 6 marks it shared.
int L::UnshareBufSet()
{
    if (p && p->q->bufSet && IsBit6()) {
        Touch();
        p->q->bufSet = new (0, 0) QBufSet(*p->q->bufSet);
        flags.Clear(0x40);
        p->slots[15].Reset();
        p->slots[16].Reset();
    }
    return 1;
}

// @match 009b93c0 131 ?Collect@IdGraph@@ IdGraph::Collect
// Append the not yet visited ids of one bucket to out and mark them; 0 when out is full.
int IdGraph::Collect(int bucket, IdCollector *out)
{
    for (IdChainNode *n = buckets[bucket].head; n; n = n->next) {
        if (!IsVisited(n->id)) {
            if (out->count >= out->max)
                return 0;
            out->ids[out->count] = (unsigned short)n->id;
            SetVisited(n->id);
            out->count++;
        }
    }
    return 1;
}

// @match 00961320 188 ?GetFaceVerts@L@@ L::GetFaceVerts
// The table pointer is read once (a local) before out is written; reading it per corner makes
// cl reload it after each store.
void L::GetFaceVerts(int face, FaceVerts *out)
{
    g_faceVertTable.SetCapacity(1);
    const Vec3 *verts = g_faceVertTable.data;
    out->n = 3;
    const unsigned short *idx = &p->q->indices[face * 3];
    out->v[0] = verts[idx[0]];
    out->v[1] = verts[idx[1]];
    out->v[2] = verts[idx[2]];
}

// @match 009b8cb0 180 ?Add@NodeListOwner@@ NodeListOwner::Add
// A new node at the head: built by ListItem::Init from src when there is one, else from the
// arguments.
void NodeListOwner::Add(int a, int b, const ListItemSrc *src, int d, float e, int f)
{
    ListNode *n = new (0, 0) ListNode;
    if (n == 0)
        return;
    if (src) {
        n->Init(a, b, src->unk_02, src, d, e, f);
    } else {
        n->unk_00 = a;
        n->unk_04 = d;
        n->unk_08 = b;
        n->unk_14 = e;
        n->unk_18 = f;
        n->unk_0c = 0;
    }
    list.PushFront(n);
}

// (near, parked; scratch builds only) all but the order of the node constructor's zero stores
// against the apStrDup argument pushes (the game pushes the last zero, stores +0x00..+0x0c,
// then pushes the rest; cl pushes all three first); init-list and body constructors and nested
// ifs vs early returns were tried.
// 009839d0 109 StrNodeList::Add
StrNode *StrNodeList::Add(const char *name)
{
    StrNode *n = new (0, 0) StrNode;
    if (n == 0)
        return 0;
    n->name = apStrDup(name, 0, 0);
    if (n->name == 0)
        return 0;
    if (head == 0) {
        head = n;
        return n;
    }
    n->next = head->next;
    head->next = n;
    return n;
}

// (near, parked; scratch builds only) all but the place of `back.count = 0`: the game stores it
// right after pushing the comparator, before loading front's data and count; cl sinks it to
// the call (a pointer to front was tried too).
// 009b8500 151 ItemDoubleBuffer::Flip
void ItemDoubleBuffer::Flip()
{
    front.Swap(back);
    unk_18 = 0;
    for (int i = 0; i < back.count; i++)
        back.data[i].~ListItem();
    back.count = 0;
    qsort(front.data, front.count, sizeof(ListItem), CompareListItems);
}
