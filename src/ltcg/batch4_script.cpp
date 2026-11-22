// Batch 4: the script-object base constructor (0087f7f0, 43 callers in the game) and
// some of the small derived constructors. All are whole-program code: `this` arrives
// and leaves in eax. Names and field meanings are placeholders.
// Near (batch 4): LTCG inlines the base constructor into every derived constructor,
// as in the pilot1 wall; adding 36 more stand-in callers did not change that. The base
// itself is 56 vs 52 bytes: the original copies "no script" with the source pointer
// in ecx and esi = dest - src (an inlined strcpy-style loop we did not reproduce).
#include "../vpad.h"

struct ScriptObj {
    int unk04;                                  // +0x04
    int id;                                     // +0x08
    char name[64];                              // +0x0c
    unsigned int flags;                         // +0x4c
    ScriptObj();
    virtual void Run();
};

// @near 0087f7f0 52 ??0ScriptObj@@ ScriptObj::ScriptObj
ScriptObj::ScriptObj()
{
    id = -1;
    flags = 0x400;
    unk04 = 0;
    const char *src = "no script";
    for (int i = 0; (name[i] = src[i]) != 0; i++)
        ;
}

// 0048b780: two ints and two floats, plus flag 0x1000.
struct ScriptPair : ScriptObj {
    int a, b;                                   // +0x50, +0x54
    float fa, fb;                               // +0x58, +0x5c
    int unk60;                                  // +0x60
    ScriptPair() : a(0), b(0), fa(0.0f), fb(0.0f) { flags |= 0x1000; }
    virtual void Run();
};

// 0048b7e0: ScriptPair with its own vtable.
struct ScriptPair2 : ScriptPair {
    ScriptPair2() {}
    virtual void Run();
};

// 00477bf0
struct ScriptRef : ScriptObj {
    int ref;                                    // +0x50
    int index;                                  // +0x54
    ScriptRef() : ref(0), index(-1) {}
    virtual void Run();
};

// 004830d0
struct ScriptRef3 : ScriptObj {
    int ref;                                    // +0x50
    int index;                                  // +0x54
    int extra;                                  // +0x58
    ScriptRef3() : ref(0), index(-1), extra(0) {}
    virtual void Run();
};

// 00483c30
struct ScriptVal : ScriptObj {
    int ref;                                    // +0x50
    float value;                                // +0x54
    ScriptVal() : ref(0), value(0.0f) {}
    virtual void Run();
};

// The constructors are only named here; the matched code is what the class
// definitions above generate.
// @near 0048b780 40 ??0ScriptPair@@ ScriptPair::ScriptPair
// @near 0048b7e0 46 ??0ScriptPair2@@ ScriptPair2::ScriptPair2
// @near 00477bf0 26 ??0ScriptRef@@ ScriptRef::ScriptRef
// @near 004830d0 27 ??0ScriptRef3@@ ScriptRef3::ScriptRef3
// @near 00483c30 27 ??0ScriptVal@@ ScriptVal::ScriptVal

// ---- definitions the link needs (not part of the comparison) ----
void ScriptObj::Run() {}
void ScriptPair::Run() {}
void ScriptPair2::Run() {}
void ScriptRef::Run() {}
void ScriptRef3::Run() {}
void ScriptVal::Run() {}

// The game creates these from one big factory switch (around 00484151).
ScriptObj *CreateScriptObj(int type)
{
    switch (type) {
    case 0: return new ScriptPair;
    case 1: return new ScriptPair2;
    case 2: return new ScriptRef;
    case 3: return new ScriptRef3;
    case 4: return new ScriptVal;
    }
    return 0;
}

typedef ScriptObj *(*FnCreate)(int);
volatile FnCreate g_rootScript = &CreateScriptObj;

void LTCG_ROOTS_batch4_script()
{
    g_rootScript(0);
}
