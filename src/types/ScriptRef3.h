#ifndef TYPES_SCRIPTREF3_H
#define TYPES_SCRIPTREF3_H
#include "ScriptObj.h"
#include "ScriptRefIndex.h"

// 004830d0
struct ScriptRef3 : ScriptObj, ScriptRefIndex {
    int extra;                                  // +0x58
    ScriptRef3() : extra(0) {}
    virtual void Run();
};

#endif
