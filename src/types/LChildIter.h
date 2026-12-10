#ifndef TYPES_LCHILDITER_H
#define TYPES_LCHILDITER_H
#include "L.h"

// Walks the circular child list of an L once (00985310, 009858f0). 16 bytes: L::MarkIf
// (009444c0) keeps one in a 16-byte frame with head spilled at +4, so a field comes first.
struct LChildIter {
    int unk_00;                                 // +0x00 unknown (never touched by the walks)
    L *head;                                    // +0x04
    int started;                                // +0x08
    L *cur;                                     // +0x0c
    LChildIter(L *first) : head(first), started(0), cur(first) {}
    // Empty walk, then Begin (L::MarkIf 009444c0 / L::SetMode 00944400 zero all three fields
    // first and fill head / cur only when the parent is not 0).
    LChildIter() : head(0), started(0), cur(0) {}
    void Begin(L *parent)
    {
        if (parent) {
            head = parent->children;
            cur = head;
        }
    }
    // First child of parent, or 0 for no parent.
    static L *FirstOf(L *parent) { return parent ? parent->children : 0; }
    bool More() const { return head && (!started || cur != head); }
    void Next()
    {
        cur = cur->next;
        started = 1;
    }
};

#endif
