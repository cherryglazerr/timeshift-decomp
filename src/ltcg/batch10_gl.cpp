// batch10 (boilerplate sweep), LTCG part: deleting destructors and the default methods
// that free memory. These modules are /GL: the global operator delete is inlined and
// frees through 007f5290 with the pointer in eax. The other default methods are in
// src/batch10.cpp (built plain, also linked here without /GL).
#include "../types/inpINPUT.h"
#include "../types/cfg_CFG_MNG.h"
#include "../types/cfg_USER.h"
#include "../types/PARAM_TYPE.h"
#include "../types/SharedRef.h"
#include "../types/txmMANAGER.h"
#include "../types/cgmWED_TS.h"
#include "../types/con_CONSOLE_CALLBACK.h"
#include "../types/harness/Batch10Roots.h"

// ---------------------------------------------------------------------------
// Deleting destructors of the classes with inline (empty) virtual destructors.

// @match 00785870 29 ??_GinpINPUT@@ inpINPUT::`scalar deleting destructor'
// (inline ~inpINPUT, src/types/inpINPUT.h)

// @match 00747b40 29 ??_GcgmWED_SYS@@ cgmWED_SYS::`scalar deleting destructor'
// (inline ~cgmWED_SYS, src/types/cgmWED_SYS.h)

// @match 008f2a40 29 ??_GcgmWED_TS@@ cgmWED_TS::`scalar deleting destructor'
// (implicit ~cgmWED_TS; stores the cgmWED_SYS vtable)

// @match 007e9be0 42 ??_GCONSOLE_CALLBACK@con@@ con::CONSOLE_CALLBACK::`scalar deleting destructor'
// (inline ~CONSOLE_CALLBACK; destroys the name string)

// @match 004f8c80 29 ??_G?$PARAM_TYPE@_N@@ PARAM_TYPE<bool>::`scalar deleting destructor'
// @match 00403000 29 ??_G?$PARAM_TYPE@H@@ PARAM_TYPE<int>::`scalar deleting destructor'
// @match 00506f50 29 ??_G?$PARAM_TYPE@K@@ PARAM_TYPE<unsigned long>::`scalar deleting destructor'
// @match 00415750 29 ??_G?$PARAM_TYPE@M@@ PARAM_TYPE<float>::`scalar deleting destructor'
// @match 00415770 29 ??_G?$PARAM_TYPE@USharedRef@@@@ PARAM_TYPE<dsTSTRING<char>>::`scalar deleting destructor'
// (implicit ~PARAM_TYPE<T>; stores the PARAM_TYPE_ID vtable)

// Destructors defined out of line in the game (in src/ltcg/nogl/batch10_stubs.cpp here).

// @match 00764b50 28 ??_GtxmMANAGER@@ txmMANAGER::`scalar deleting destructor'
// (calls ~txmMANAGER 00764b90)

// @match 007e6ae0 28 ??_GCFG_MNG@cfg@@ cfg::CFG_MNG::`scalar deleting destructor'
// (calls ~CFG_MNG 007e6b00)

// @match 007eda10 28 ??_GUSER@cfg@@ cfg::USER::`scalar deleting destructor'
// (calls ~USER 007ed980)

// ---------------------------------------------------------------------------
// Default methods that release a string.

// @match 007e68b0 19 ?vf06@CFG_MNG@cfg@@ cfg::CFG_MNG::vf06
int cfg::CFG_MNG::vf06(SharedRef, int) { return 0; }

// @match 004156b0 19 ?Destruct@?$PARAM_TYPE@USharedRef@@@@ PARAM_TYPE<dsTSTRING<char>>::Destruct
template <> void PARAM_TYPE<SharedRef>::Destruct(void *p)
{
    ((SharedRef *)p)->~SharedRef();
}

// @match 00415b20 38 ?Copy@?$PARAM_TYPE@USharedRef@@@@ PARAM_TYPE<dsTSTRING<char>>::Copy
template <> void PARAM_TYPE<SharedRef>::Copy(const void *src, void *dst)
{
    SharedRef *out = (SharedRef *)dst;
    *out = *(const SharedRef *)src;
}

// ---------------------------------------------------------------------------
// Harness.

volatile int g_b10Pick;

static PARAM_TYPE_ID *NewParam()
{
    switch (g_b10Pick) {
    case 0: return new PARAM_TYPE<bool>;
    case 1: return new PARAM_TYPE<int>;
    case 2: return new PARAM_TYPE<unsigned long>;
    case 3: return new PARAM_TYPE<float>;
    }
    return new PARAM_TYPE<SharedRef>;
}

static inpINPUT *NewInput() { return new inpINPUT_ROOT; }
static cfg::CFG_MNG *NewCfg() { return new CFG_MNG_ROOT; }
static cfg::USER *NewUser() { return new USER_ROOT; }
static txmMANAGER *NewTxm() { return new txmMANAGER; }
static cgmWED_SYS *NewWed() { return new cgmWED_TS; }
static con::CONSOLE_CALLBACK *NewCon() { return new con::CONSOLE_CALLBACK; }

PARAM_TYPE_ID *(*volatile g_b10NewParam)() = NewParam;
inpINPUT *(*volatile g_b10NewInput)() = NewInput;
cfg::CFG_MNG *(*volatile g_b10NewCfg)() = NewCfg;
cfg::USER *(*volatile g_b10NewUser)() = NewUser;
txmMANAGER *(*volatile g_b10NewTxm)() = NewTxm;
cgmWED_SYS *(*volatile g_b10NewWed)() = NewWed;
con::CONSOLE_CALLBACK *(*volatile g_b10NewCon)() = NewCon;

void LTCG_ROOTS_batch10_gl()
{
    delete g_b10NewParam();
    delete g_b10NewInput();
    delete g_b10NewCfg();
    delete g_b10NewUser();
    delete g_b10NewTxm();
    delete g_b10NewWed();
    delete g_b10NewCon();
}
