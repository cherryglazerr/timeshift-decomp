#ifndef TYPES_LCHILDITER_H
#define TYPES_LCHILDITER_H
#include "L.h"

// Walks the circular child list of an L once (00985310, 009858f0).
struct LChildIter {
    L *head;
    int started;
    L *cur;
    LChildIter(L *first) : head(first), started(0), cur(first) {}
    // First child of parent, or 0 for no parent (L::SetMode 00944400 builds its iterator so,
    // testing `this` first).
    static L *FirstOf(L *parent) { return parent ? parent->children : 0; }
    bool More() const { return head && (!started || cur != head); }
    void Next()
    {
        cur = cur->next;
        started = 1;
    }
};

#endif
