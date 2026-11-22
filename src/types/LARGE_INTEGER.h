#ifndef TYPES_LARGE_INTEGER_H
#define TYPES_LARGE_INTEGER_H
#include "WinTypes.h"


typedef union _LARGE_INTEGER {
    struct {
        DWORD LowPart;
        LONG HighPart;
    } u;
    __int64 QuadPart;
} LARGE_INTEGER;

#endif
