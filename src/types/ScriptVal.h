#ifndef TYPES_SCRIPTVAL_H
#define TYPES_SCRIPTVAL_H
#include "ScriptObj.h"
#include "ScriptRefBase.h"

// 00483c30
struct ScriptVal : ScriptObj, ScriptRefBase {
    float value;                                // +0x54
    ScriptVal() : value(0.0f) {}
    virtual void Run();
};

#endif
