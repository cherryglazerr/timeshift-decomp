#ifndef TYPES_SSLCT_FUNC_H
#define TYPES_SSLCT_FUNC_H
#include "sslCT_FUNC_BASE.h"
#include "sslCT_NAME_SOURCE.h"
#include "apSTRING.h"

// sslCT_FUNC (RTTI .?AVsslCT_FUNC@@, base sslCT_FUNC_BASE), vtable 00d1b3e4, 7 slots.
// Only what batch16 used.
struct sslCT_FUNC : sslCT_FUNC_BASE {
    virtual apSTRING vf03();                    // slot 3: 00910c70 (the name, "any" without a source)
    int unk_04[27];                             // +0x04 unknown
    sslCT_NAME_SOURCE *nameSource;              // +0x70
};

#endif
