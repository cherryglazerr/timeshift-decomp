#ifndef TYPES_CGMQUERY_H
#define TYPES_CGMQUERY_H

// cgmQUERY (RTTI .?AVcgmQUERY@@, no base classes), vtable 00dc8bfc. Every slot but the
// destructor returns 1 (default "accept" answers). Names unknown.
class cgmQUERY {
public:
    virtual int vf00(int a, int b);             // 008f1be0
    virtual int vf01(int a, int b);             // 008f1bd0
    virtual int vf02(int a, int b);             // 008f1bf0
    virtual int vf03(int a, int b);             // 008f1c00
    virtual int vf04(int a, int b);             // 008f1c10
    virtual ~cgmQUERY() {}                      // slot 5: 008f1c30 (deleting)
};

#endif
