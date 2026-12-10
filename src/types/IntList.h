#ifndef TYPES_INTLIST_H
#define TYPES_INTLIST_H
#include "IntListNode.h"

// PLACEHOLDER: a doubly linked list with a count (caller of PushBack: 00948cb0).
struct IntList {
    int count;                                  // +0x00
    IntListNode *head;                          // +0x04
    IntListNode *tail;                          // +0x08

    void PushBack(const int &v);                // 00947270 (placeholder name)
};

#endif
