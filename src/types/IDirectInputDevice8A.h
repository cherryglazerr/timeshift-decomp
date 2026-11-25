#ifndef TYPES_IDIRECTINPUTDEVICE8A_H
#define TYPES_IDIRECTINPUTDEVICE8A_H
#include "WinTypes.h"

// dinput.h IDirectInputDevice8A, slots 0-13 (COM methods are __stdcall).
struct IDirectInputDevice8A {
    virtual long __stdcall QueryInterface(const void *iid, void **out);                 // slot 0
    virtual unsigned long __stdcall AddRef();                                            // slot 1
    virtual unsigned long __stdcall Release();                                           // slot 2
    virtual long __stdcall GetCapabilities(void *caps);                                  // slot 3
    virtual long __stdcall EnumObjects(void *callback, void *ref, DWORD flags);          // slot 4
    virtual long __stdcall GetProperty(const void *guid, void *header);                  // slot 5
    virtual long __stdcall SetProperty(const void *guid, const void *header);            // slot 6
    virtual long __stdcall Acquire();                                                    // slot 7
    virtual long __stdcall Unacquire();                                                  // slot 8
    virtual long __stdcall GetDeviceState(DWORD size, void *data);                       // slot 9
    virtual long __stdcall GetDeviceData(DWORD size, void *data, DWORD *n, DWORD flags); // slot 10
    virtual long __stdcall SetDataFormat(const void *format);                            // slot 11
    virtual long __stdcall SetEventNotification(void *event);                            // slot 12
    virtual long __stdcall SetCooperativeLevel(HWND hwnd, DWORD flags);                  // slot 13
};

#endif
