#ifndef TYPES_REFOBJ_H
#define TYPES_REFOBJ_H
#include "WinTypes.h"

// Object with an interlocked reference count first, as sslDATA_TYPE_REFOBJ values hold
// it. AddRef/Release are out of line (InterlockedIncrement/InterlockedDecrement on refs).
struct RefObj {
    LONG refs;                                  // +0x00
    void AddRef();                              // 007e4af0
    void Release();                             // 007e4b00
};

#endif
