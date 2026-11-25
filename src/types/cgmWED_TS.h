#ifndef TYPES_CGMWED_TS_H
#define TYPES_CGMWED_TS_H
#include "cgmWED_SYS.h"
#include "cgmWED_TABLE.h"

// cgmWED_TS (RTTI .?AVcgmWED_TS@@, base cgmWED_SYS), vtable 00dc8c58. Names unknown
// except GetName (slot 7 returns "unnamed").
class cgmWED_TS : public cgmWED_SYS {
public:
    virtual void vf03();                        // 008f2980
    virtual int vf04();                         // 008f2990
    virtual int vf05(int a);                    // 008f29a0
    virtual int vf06(int a, int b);             // 008f29b0
    virtual const char *GetName();              // 00747b00
    virtual float vf08(int a);                  // 00747b10

    cgmWED_TABLE *table;                        // +0x38
};

#endif
