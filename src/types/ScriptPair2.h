#ifndef TYPES_SCRIPTPAIR2_H
#define TYPES_SCRIPTPAIR2_H
#include "ScriptPair.h"


// 0048b7e0: ScriptPair with its own vtable.
struct ScriptPair2 : ScriptPair {
    ScriptPair2() {}
    virtual void Run();
};

#endif
