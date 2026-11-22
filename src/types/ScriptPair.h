#ifndef TYPES_SCRIPTPAIR_H
#define TYPES_SCRIPTPAIR_H
#include "ScriptObj.h"


// 0048b780: two ints and two floats, plus flag 0x1000.
struct ScriptPair : ScriptObj {
    int a, b;                                   // +0x50, +0x54
    float fa, fb;                               // +0x58, +0x5c
    int unk_60;
    ScriptPair() : a(0), b(0), fa(0.0f), fb(0.0f) { flags |= 0x1000; }
    virtual void Run();
};

#endif
