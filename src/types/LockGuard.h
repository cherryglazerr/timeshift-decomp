#ifndef TYPES_LOCKGUARD_H
#define TYPES_LOCKGUARD_H
#include "GlobalLock.h"

// Holds a GlobalLock for a scope (00682a20). The two words after the lock pointer
// are cleared once the lock is held and never read there.
struct LockGuard {
    GlobalLock *lock;                           // +0x00
    int unk_04;
    int unk_08;
    LockGuard(GlobalLock *l) : lock(l)
    {
        l->Lock();
        unk_04 = 0;
        unk_08 = 0;
    }
    ~LockGuard() { lock->Unlock(); }
};

#endif
