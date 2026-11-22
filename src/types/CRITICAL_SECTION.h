#ifndef TYPES_CRITICAL_SECTION_H
#define TYPES_CRITICAL_SECTION_H
#include "WinTypes.h"


struct CRITICAL_SECTION {
    void *debugInfo;
    LONG lockCount;
    LONG recursionCount;
    void *owner;
    void *lockSemaphore;
    unsigned long spinCount;
};

#endif
