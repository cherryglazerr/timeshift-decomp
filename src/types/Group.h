#ifndef TYPES_GROUP_H
#define TYPES_GROUP_H
#include "GroupNode.h"

// One 16-byte entry of GroupTable: a doubly linked list of nodes (00947d70). Placeholder name.
struct Group {
    int unk_00;                                 // +0x00
    int count;                                  // +0x04 (nodes)
    GroupNode *head;                            // +0x08
    GroupNode *tail;                            // +0x0c
    GroupNode *Find(int id) const
    {
        for (GroupNode *n = head; n; n = n->next)
            if (n->id == id)
                return n;
        return 0;
    }
    void Unlink(GroupNode *n)
    {
        if (n->prev == 0)
            head = n->next;
        else
            n->prev->next = n->next;
        if (n->next == 0)
            tail = n->prev;
        else
            n->next->prev = n->prev;
    }
};

#endif
