#ifndef TYPES_IDNODELIST_H
#define TYPES_IDNODELIST_H
#include "IdNode.h"

// The free nodes of an IdSet (+0x20): a doubly linked list.
struct IdNodeList {
    IdNode *head;                               // +0x00
    IdNode *tail;                               // +0x04
    int count;                                  // +0x08
    void InsertAfter(IdNode *after, IdNode *n)
    {
        if (head == 0) {
            n->prev = 0;
            n->next = 0;
            count++;
            head = n;
            tail = n;
        } else {
            n->next = after->next;
            n->prev = after;
            after->next = n;
            if (n->next == 0) {
                count++;
                tail = n;
            } else {
                n->next->prev = n;
                count++;
            }
        }
    }
    void Append(IdNode *n) { InsertAfter(tail, n); }
};

#endif
