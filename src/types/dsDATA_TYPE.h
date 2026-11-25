#ifndef TYPES_DSDATA_TYPE_H
#define TYPES_DSDATA_TYPE_H

// dsDATA_TYPE (RTTI .?AVdsDATA_TYPE@@), vtable 00d20a58. Slots 0 and 1 are pure, the
// others are at 0x9c8890-0x9c8bd0 (the "gap" region); the destructor 009c8880 is out
// of line and the virtual destructor is slot 12. Names unknown.
class dsDATA_TYPE {
public:
    virtual const char *GetName() = 0;          // slot 0
    virtual void vf01() = 0;                    // slot 1
    virtual void vf02(void *p);                 // 009c8890
    virtual void vf03(void *dst, const void *src);  // 009c88a0
    virtual void vf04(void *p);                 // 009c88c0
    virtual int vf05(int a, int b);             // 009c88d0
    virtual int vf06(int a, int b);             // 009c8900
    virtual void vf07();                        // 009c8920
    virtual void vf08();                        // 009c8930
    virtual void vf09();                        // 009c9790
    virtual int vf10(int a, int b, int c, int d);   // 009c8940
    virtual int vf11(int a, int b);             // 009c8950
    virtual ~dsDATA_TYPE();                     // 009c8880 (slot 12)
};

#endif
