#ifndef TYPES_SCRIPTREF_H
#define TYPES_SCRIPTREF_H
#include "ScriptObj.h"
#include "ScriptRefIndex.h"

// 00477bf0
struct ScriptRef : ScriptObj, ScriptRefIndex {
    ScriptRef() {}
    virtual void Run();
};

#endif
