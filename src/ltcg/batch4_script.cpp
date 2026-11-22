// Batch 4: the script-object base constructor (0087f7f0, 43 callers in the game) and
// some of the small derived constructors. All are whole-program code: `this` arrives
// and leaves in eax. Names and field meanings are placeholders.
// Near (batch 4): LTCG inlines the base constructor into every derived constructor,
// as in the pilot1 wall; adding 36 more stand-in callers did not change that. The base
// itself is 56 vs 52 bytes: the original copies "no script" with the source pointer
// in ecx and esi = dest - src (an inlined strcpy-style loop we did not reproduce).
#include "../types/ScriptPair2.h"
#include "../types/ScriptRef.h"
#include "../types/ScriptRef3.h"
#include "../types/ScriptVal.h"

// @near 0087f7f0 52 ??0ScriptObj@@ ScriptObj::ScriptObj
ScriptObj::ScriptObj()
{
    id = -1;
    flags = 0x400;
    unk_04 = 0;
    const char *src = "no script";
    for (int i = 0; (name[i] = src[i]) != 0; i++)
        ;
}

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
