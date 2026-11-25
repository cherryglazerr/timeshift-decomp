#ifndef TYPES_CFG_STORAGE_H
#define TYPES_CFG_STORAGE_H
#include "SharedRef.h"
#include "Range.h"

namespace cfg {

// cfg::STORAGE (RTTI .?AVSTORAGE@cfg@@, no base classes), vtable 00dbc738. Slots 1-4
// are pure. Names unknown.
class STORAGE {
public:
    virtual ~STORAGE() {}                       // slot 0: 007ec500 (deleting)
    virtual int vf01(Range *s, const SharedRef &name, int c, int d, int e, int f) = 0;
    virtual void vf02() = 0;
    virtual int vf03() = 0;
    virtual int vf04() = 0;
};

}

#endif
