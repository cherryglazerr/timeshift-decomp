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
};

#endif
