#ifndef TYPES_SCRIPTREF3_H
#define TYPES_SCRIPTREF3_H
#include "ScriptObj.h"


// 004830d0
struct ScriptRef3 : ScriptObj {
    int ref;                                    // +0x50
    int index;                                  // +0x54
    int extra;                                  // +0x58
    ScriptRef3() : ref(0), index(-1), extra(0) {}
    virtual void Run();
};

#endif
