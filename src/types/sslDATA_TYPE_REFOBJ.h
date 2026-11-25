#ifndef TYPES_SSLDATA_TYPE_REFOBJ_H
#define TYPES_SSLDATA_TYPE_REFOBJ_H
#include "dsDATA_TYPE.h"
#include "RefValue.h"

// sslDATA_TYPE_REFOBJ (RTTI, base dsDATA_TYPE), vtable 00d1a710: the script data type
// "object" (slot 0 returns that name). Slots 2-4 construct, copy and destroy a
// RefValue. The deleting destructor 00905810 frees through 007e45e0. Names unknown.
class sslDATA_TYPE_REFOBJ : public dsDATA_TYPE {
public:
    virtual const char *GetName();              // 009057c0
    virtual void vf01();                        // 009059c0
    virtual void vf02(void *p);                 // 00905840
    virtual void vf03(void *dst, const void *src);  // 00905850
    virtual void vf04(void *p);                 // 00905870
    virtual int vf05(int a, int b);             // 009057d0
    virtual int vf06(int a, int b);             // 009057e0
    virtual void vf07();                        // 00905a50
    virtual void vf08();                        // 00905bc0
    virtual void vf09();                        // 00905890
};

#endif
