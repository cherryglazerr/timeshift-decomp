#ifndef TYPES_CGMWED_SYS_H
#define TYPES_CGMWED_SYS_H

// cgmWED_SYS (RTTI .?AVcgmWED_SYS@@, no base classes), vtable 00dc8bd4. Slots 3 and 4
// are pure. Names unknown.
class cgmWED_SYS {
public:
    virtual ~cgmWED_SYS() {}                    // slot 0: 00747b40 (deleting)
    virtual void vf01();                        // 008f1cb0
    virtual void vf02();                        // 008f1fe0
    virtual void vf03() = 0;                    // slot 3
    virtual int vf04() = 0;                     // slot 4

    int unk_04[13];
};

#endif
