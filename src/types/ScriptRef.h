#ifndef TYPES_SCRIPTREF_H
#define TYPES_SCRIPTREF_H
#include "ScriptObj.h"


// 00477bf0
struct ScriptRef : ScriptObj {
    int ref;                                    // +0x50
    int index;                                  // +0x54
    ScriptRef() : ref(0), index(-1) {}
    virtual void Run();
};

#endif
