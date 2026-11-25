#ifndef TYPES_CFG_STORAGE_PC_H
#define TYPES_CFG_STORAGE_PC_H
#include "cfg_STORAGE.h"

namespace cfg {

// cfg::STORAGE_PC (RTTI, base cfg::STORAGE), vtable 00dbc750. Implicit destructor (the
// deleting destructor 007ec580 stores the cfg::STORAGE vtable). Names unknown.
class STORAGE_PC : public STORAGE {
public:
    virtual int vf01(Range *s, const SharedRef &name, int c, int d, int e, int f);  // 007ec5e0
    virtual void vf02();                        // 007ec600
    virtual int vf03();                         // 007ec520
    virtual int vf04();                         // 007ec530
};

}

#endif
