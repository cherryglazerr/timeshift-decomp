#ifndef TYPES_LISTNODE_H
#define TYPES_LISTNODE_H
#include "ListItem.h"
#include "ListLink.h"


struct ListNode : ListItem, ListLink {
    ListNode *Prev() const { return static_cast<ListNode *>(prev); }
    ListNode *Next() const { return static_cast<ListNode *>(next); }
};

#endif
