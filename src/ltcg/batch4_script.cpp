// Batch 4: the script-object base constructor (0087f7f0, 43 callers in the game) and
// some of the small derived constructors. All are whole-program code: `this` arrives
// and leaves in eax. Names and field meanings are placeholders.
// Batch 12: with the base constructor in a module built with /Ob1
// (batch12_scriptobj.cpp) it stays a call, as in the game, also from these /Ob2
// callers: the callee module's /Ob setting decides.
// Batch 13: ScriptRef, ScriptRef3 and ScriptVal match once their fields at +0x50 come
// from a second, non-polymorphic base (ScriptRefBase / ScriptRefIndex): base
// constructors run before the vptr store, so the game stores +0x50 first. ScriptPair
// (and ScriptPair2) still ORs flag 0x1000 before the vptr store where the game does it
// last; ScriptPair2 also lacks the game's dead ScriptPair vptr store (40 vs 46).
#include "../types/ScriptPair2.h"
#include "../types/ScriptRef.h"
#include "../types/ScriptRef3.h"
#include "../types/ScriptVal.h"

// ScriptObj::ScriptObj (0087f7f0) is in batch12_scriptobj.cpp (built with /Ob1).

// The constructors are only named here; the matched code is what the class
// definitions above generate.
// @near 0048b780 40 ??0ScriptPair@@ ScriptPair::ScriptPair
// @near 0048b7e0 46 ??0ScriptPair2@@ ScriptPair2::ScriptPair2
// @match 00477bf0 26 ??0ScriptRef@@ ScriptRef::ScriptRef
// @match 004830d0 27 ??0ScriptRef3@@ ScriptRef3::ScriptRef3
// @match 00483c30 27 ??0ScriptVal@@ ScriptVal::ScriptVal

// ---- definitions the link needs (not part of the comparison) ----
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
