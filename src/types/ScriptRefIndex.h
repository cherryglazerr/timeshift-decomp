#ifndef TYPES_SCRIPTREFINDEX_H
#define TYPES_SCRIPTREFINDEX_H
#include "ScriptRefBase.h"

// A script reference with an index (-1 = none); base of ScriptRef and ScriptRef3.
struct ScriptRefIndex : ScriptRefBase {
    int index;                                  // +0x04 (object +0x54)
    ScriptRefIndex() : index(-1) {}
};

#endif
