// Link stubs for src/ltcg/batch10_gl.cpp, compiled WITHOUT /GL (listed in
// src/ltcg/nogl.txt): slots of the batch10 classes that are not reconstructed (or are
// matched elsewhere as free functions), so that the vtables link. Not part of any
// comparison.
#include "../../types/inpINPUT.h"
#include "../../types/cfg_CFG_MNG.h"
#include "../../types/cfg_USER.h"
#include "../../types/PARAM_TYPE.h"
#include "../../types/SharedRef.h"
#include "../../types/txmMANAGER.h"
#include "../../types/cgmWED_TS.h"
#include "../../types/con_CONSOLE_CALLBACK.h"
#include "../../types/harness/Batch10Roots.h"

volatile int g_b10Sink;

int inpINPUT::vf01(unsigned int *c) { *c = 1; return 1; }
void inpINPUT::vf02() { g_b10Sink = 2; }
void inpINPUT::vf05(int a) { g_b10Sink = a; }
void inpINPUT::vf06(int a) { g_b10Sink = a + 6; }
void inpINPUT::vf07(int a, int b) { g_b10Sink = a + b; }
void inpINPUT::vf08(int a) { g_b10Sink = a + 8; }
int inpINPUT::vf10() { return 10; }
void inpINPUT::vf12(int a) { g_b10Sink = a + 12; }
int inpINPUT::vf14(int a) { return a + 14; }
int inpINPUT::vf15(int a) { return a + 15; }
int inpINPUT::vf16() { return 16; }
int inpINPUT::vf17(int a) { return a + 17; }
int inpINPUT::vf18(int a) { return a + 18; }
int inpINPUT::vf19(int a) { return a + 19; }
int inpINPUT::vf20(int a) { return a + 20; }
int inpINPUT::vf21(int a, int b) { return a + b + 21; }
int inpINPUT::vf22() { return 22; }
void inpINPUT::vf23() { g_b10Sink = 23; }
void inpINPUT::vf24() { g_b10Sink = 24; }
void inpINPUT::vf25(int a) { g_b10Sink = a + 25; }
void inpINPUT::vf26() { g_b10Sink = 26; }
int inpINPUT::vf27() { return 27; }
void inpINPUT::vf28() { g_b10Sink = 28; }
void inpINPUT::vf29() { g_b10Sink = 29; }
int inpINPUT::vf30() { return 30; }
void inpINPUT::vf31() { g_b10Sink = 31; }
void inpINPUT::vf32() { g_b10Sink = 32; }
int inpINPUT::vf33() { return 33; }
void inpINPUT::vf34() { g_b10Sink = 34; }
int inpINPUT_ROOT::vf11() { return 11; }

void cfg::CFG_MNG::vf05(int a) { g_b10Sink = a + 105; }
int cfg::CFG_MNG::vf08() { return 108; }
void cfg::CFG_MNG::vf10(int a) { g_b10Sink = a + 110; }
void cfg::CFG_MNG::vf11(int a) { g_b10Sink = a + 111; }
cfg::CFG_MNG::~CFG_MNG() { g_b10Sink = 112; }                                // 007e6b00
int CFG_MNG_ROOT::vf00() { return 100; }
int CFG_MNG_ROOT::vf01() { return 101; }
int CFG_MNG_ROOT::vf02() { return 102; }

int cfg::USER::vf02() { return 202; }
int cfg::USER::vf03() { return 203; }
int cfg::USER::vf04() { return 204; }
int cfg::USER::vf05() { return 205; }
int cfg::USER::vf06() { return 206; }
cfg::USER::~USER() { g_b10Sink = 207; }                                      // 007ed980
int USER_ROOT::vf01() { return 201; }

txmMANAGER::~txmMANAGER() { g_b10Sink = 300; }                               // 00764b90
void txmMANAGER::vf02() { g_b10Sink = 302; }
void txmMANAGER::vf03() { g_b10Sink = 303; }
int txmMANAGER::vf04(int a, int b, int c) { return a + b + c; }
void txmMANAGER::vf05() { g_b10Sink = 305; }
int txmMANAGER::vf06(int a) { return a + 306; }
int txmMANAGER::vf07(int a) { return a + 307; }
int txmMANAGER::vf08(int a, int b) { return a + b + 308; }

void cgmWED_SYS::vf01() { g_b10Sink = 401; }
void cgmWED_SYS::vf02() { g_b10Sink = 402; }
int cgmWED_TS::vf04() { return table->count; }

void con::CONSOLE_CALLBACK::vf01() { g_b10Sink = 501; }
void con::CONSOLE_CALLBACK::vf02() { g_b10Sink = 502; }
void con::CONSOLE_CALLBACK::vf03() { g_b10Sink = 503; }
void con::CONSOLE_CALLBACK::vf04(int a) { g_b10Sink = a + 504; }

template <> void PARAM_TYPE<bool>::Construct(void *p) { g_b10Sink = (int)p; }
template <> void PARAM_TYPE<bool>::Destruct(void *p) { g_b10Sink = (int)p + 1; }
template <> int PARAM_TYPE<bool>::GetTypeId() const { return PARAM_BOOL; }    // 004f8c20

template <> void PARAM_TYPE<int>::Construct(void *p) { g_b10Sink = (int)p + 2; }  // 00402f80
template <> void PARAM_TYPE<int>::Destruct(void *p) { g_b10Sink = (int)p + 3; }
template <> void PARAM_TYPE<int>::Copy(const void *s, void *d) { *(int *)d = *(const int *)s; }  // 00403220
template <> void *PARAM_TYPE<int>::GetPtr(void *v) { g_b10Sink = 4; return v; }

template <> void PARAM_TYPE<unsigned long>::Construct(void *p) { g_b10Sink = (int)p + 5; }
template <> void PARAM_TYPE<unsigned long>::Destruct(void *p) { g_b10Sink = (int)p + 6; }
template <> int PARAM_TYPE<unsigned long>::Get(const void *, void *, const PARAM_TYPE_ID *t, int) { return t->GetTypeId(); }
template <> int PARAM_TYPE<unsigned long>::Set(const void *, const PARAM_TYPE_ID *t, void *, int) { return t->GetTypeId() + 1; }
template <> void PARAM_TYPE<unsigned long>::Copy(const void *s, void *d) { *(unsigned long *)d = *(const unsigned long *)s; }
template <> void *PARAM_TYPE<unsigned long>::GetPtr(void *v) { g_b10Sink = 7; return v; }

template <> void PARAM_TYPE<float>::Construct(void *p) { g_b10Sink = (int)p + 8; }
template <> void PARAM_TYPE<float>::Destruct(void *p) { g_b10Sink = (int)p + 9; }
template <> int PARAM_TYPE<float>::Set(const void *, const PARAM_TYPE_ID *t, void *, int) { return t->GetTypeId() + 2; }
template <> void PARAM_TYPE<float>::Copy(const void *s, void *d) { *(float *)d = *(const float *)s; }  // 00415a20
template <> void *PARAM_TYPE<float>::GetPtr(void *v) { g_b10Sink = 10; return v; }

template <> int PARAM_TYPE<SharedRef>::Set(const void *, const PARAM_TYPE_ID *t, void *, int) { return t->GetTypeId() + 3; }
template <> int PARAM_TYPE<SharedRef>::Equals(const void *, const void *, const PARAM_TYPE_ID *t) { return t->GetTypeId() + 4; }
