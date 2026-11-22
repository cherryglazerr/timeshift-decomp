#ifndef TYPES_SCRIPTVAL_H
#define TYPES_SCRIPTVAL_H
#include "ScriptObj.h"


// 00483c30
struct ScriptVal : ScriptObj {
    int ref;                                    // +0x50
    float value;                                // +0x54
    ScriptVal() : ref(0), value(0.0f) {}
    virtual void Run();
};

#endif
