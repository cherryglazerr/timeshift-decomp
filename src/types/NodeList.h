#ifndef TYPES_NODELIST_H
#define TYPES_NODELIST_H
#include "ListNode.h"
#include "ListIter.h"


// 009b86d0
struct NodeList {
    ListNode *last;                             // +0x00
    ListNode *first;                            // +0x04
    int count;                                  // +0x08
    ListIter Insert(ListNode *node, ListIter before);
    ListNode *Remove(ListIter it);              // 009b8760 (placeholder name; returns the node)
    // Insert before the first node (NodeListOwner::Add 009b8cb0: `this` is set up before the
    // arguments, as for an inline member).
    void PushFront(ListNode *node) { Insert(node, ListIter(first)); }
};

#endif
