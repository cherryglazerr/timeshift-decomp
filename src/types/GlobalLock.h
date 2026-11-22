#ifndef TYPES_GLOBALLOCK_H
#define TYPES_GLOBALLOCK_H
#include "CRITICAL_SECTION.h"
#include "../win32_api.h"


// The global lock at 00ec8920 (007a3b90).
struct GlobalLock {
    CRITICAL_SECTION cs;                        // +0x00
    int unk_18[2];
    bool inited;                                // +0x20
    char mode;                                  // +0x21, -1 = locking on
    int depth;                                  // +0x24
    void Init()
    {
        if (inited)
            return;
        InitializeCriticalSection(&cs);
        inited = true;
        mode = -1;
        depth = 0;
    }
    void Lock()
    {
        Init();
        if (mode != -1)
            return;
        EnterCriticalSection(&cs);
        depth++;
    }
    void Unlock()
    {
        if (mode == -1) {
            depth--;
            LeaveCriticalSection(&cs);
        }
    }
};

#endif
