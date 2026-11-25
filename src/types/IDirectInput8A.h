#ifndef TYPES_IDIRECTINPUT8A_H
#define TYPES_IDIRECTINPUT8A_H
#include "GUID.h"
#include "IDirectInputDevice8A.h"

// dinput.h IDirectInput8A, slots 0-3 (COM methods are __stdcall).
struct IDirectInput8A {
    virtual long __stdcall QueryInterface(const void *iid, void **out);                 // slot 0
    virtual unsigned long __stdcall AddRef();                                            // slot 1
    virtual unsigned long __stdcall Release();                                           // slot 2
    virtual long __stdcall CreateDevice(const GUID &guid, IDirectInputDevice8A **out, void *outer);  // slot 3
};

#endif
