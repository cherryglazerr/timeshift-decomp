#ifndef TYPES_VIDBIND_STACK_H
#define TYPES_VIDBIND_STACK_H
#include "vidBIND_ENTRY.h"

// vidRENDERER's stack of saved texture bindings (+0x120). Placeholder name; fields after
// count unknown.
struct vidBIND_STACK {
    vidBIND_ENTRY *data;                        // +0x00
    int count;                                  // +0x04
    vidBIND_ENTRY &Top() { return data[count - 1]; }
    // Drop the top entry (count is loaded once: PopBinding 00770050).
    void Pop()
    {
        int n = count - 1;
        if (n < count)
            count = n;
    }
};

#endif
