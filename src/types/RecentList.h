#ifndef TYPES_RECENTLIST_H
#define TYPES_RECENTLIST_H
#include "RecentEntry.h"

// Up to four RecentEntry, newest first (Push 0095f450), and a float set on every push.
// Placeholder name.
struct RecentList {
    int count;                                  // +0x00
    RecentEntry entries[4];                     // +0x04
    float unk_34;                               // +0x34
    void Push(int a, float t, int b);           // 0095f450 (placeholder name)
};

#endif
