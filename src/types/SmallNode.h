#ifndef TYPES_SMALLNODE_H
#define TYPES_SMALLNODE_H
#include "ListLink.h"

// PLACEHOLDER: the payload of a SmallNode (4 bytes, unknown).
struct SmallNodeItem {
    int unk_00;                                 // +0x00
};

// PLACEHOLDER: a node of a SmallNodeList: like ListNode (batch4) but with the link base at +0x04.
struct SmallNode : SmallNodeItem, ListLink {
    SmallNode *Prev() const { return static_cast<SmallNode *>(prev); }
    SmallNode *Next() const { return static_cast<SmallNode *>(next); }
};

// Iterator returned by SmallNodeList::Insert (as ListIter for NodeList).
struct SmallNodeIter {
    SmallNode *p;
    SmallNodeIter(SmallNode *n) : p(n) {}
};

#endif
