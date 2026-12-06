#ifndef TYPES_LCHILDITER_H
#define TYPES_LCHILDITER_H
#include "L.h"

// Walks the circular child list of an L once (00985310, 009858f0).
struct LChildIter {
    L *head;
    int started;
    L *cur;
    LChildIter(L *first) : head(first), started(0), cur(first) {}
    bool More() const { return head && (!started || cur != head); }
    void Next()
    {
        cur = cur->next;
        started = 1;
    }
};

#endif
