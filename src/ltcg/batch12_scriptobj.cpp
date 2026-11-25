// Batch 12 experiment: the script-object base constructor in a module of its own,
// built with /Ob1, while its derived constructors (batch4_script.cpp) keep /Ob2.
// @flags /O2 /Ob1 /Oy /GS /Gy /arch:SSE /fp:fast
#include "../types/ScriptObj.h"

// near (batch 4, 56 vs 52 bytes; the original copies "no script" with the source
// pointer in ecx and esi = dest - src): @near 0087f7f0 52 ??0ScriptObj@@ ScriptObj::ScriptObj
ScriptObj::ScriptObj()
{
    id = -1;
    flags = 0x400;
    unk_04 = 0;
    const char *src = "no script";
    for (int i = 0; (name[i] = src[i]) != 0; i++)
        ;
}

void ScriptObj::Run() {}

void LTCG_ROOTS_batch12_scriptobj()
{
}
