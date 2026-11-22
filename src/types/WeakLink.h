#ifndef TYPES_WEAKLINK_H
#define TYPES_WEAKLINK_H
#include "LinkTarget.h"


// A TargetRef that, when tracked, counts as gone once its slot is empty (00404b20).
struct WeakLink {
    char tracked;                               // +0x00
    LinkTarget **slot;                          // +0x04
    bool IsEmpty() const
    {
        if (slot == 0)
            return true;
        return *slot == 0;
    }
    LinkTarget *Get() const
    {
        if (tracked && IsEmpty())
            return 0;
        if (slot)
            return *slot;
        return 0;
    }
};

#endif
