#ifndef TYPES_NODELISTOWNER_H
#define TYPES_NODELISTOWNER_H
#include "NodeList.h"

// PLACEHOLDER: an unknown class (no vtable reference) with a NodeList at +0x04 and a cursor
// into it; Clear 009b8b20 unlinks and deletes every node, last to first.
struct NodeListOwner {
    int pending;                                // +0x00 (nodes with ListItem::unk_14 <= 0; Take
                                                // and RemoveKey decrement it)
    NodeList list;                              // +0x04
    ListNode *cursor;                           // +0x10 (walks towards the head)

    void Clear();                               // 009b8b20 (placeholder name)
    int Take(ListNode **out);                   // 009b8990 (placeholder name)
    void RemoveKey(int key);                    // 009b8a00 (placeholder name)
    void Add(int a, int b, const ListItemSrc *src, int d, float e, int f);   // 009b8cb0
};

#endif
