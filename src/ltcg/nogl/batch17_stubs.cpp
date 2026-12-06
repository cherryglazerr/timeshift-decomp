// Link stubs for src/ltcg/batch17_gl.cpp and for gen11_gl.cpp, which builds a Gen_00daa210:
// the placeholder slots batch17 declared in Gen_00daa210.h, and callees in other (non-/GL)
// modules. Built WITHOUT /GL (src/ltcg/nogl.txt).
#include "../../types/gen/Gen_00daa210.h"
#include "../../types/vidTEXTURE_MGR.h"
#include "../../types/gen/Gen_00dbd03c.h"
#include "../../types/Session.h"
#include "../../types/Random.h"

volatile int g_batch17Sink;

#define B17_S1(p) void Gen_00daa210::p() { g_batch17Sink = __LINE__; }
#define B17_S10(p) B17_S1(p##0) B17_S1(p##1) B17_S1(p##2) B17_S1(p##3) B17_S1(p##4) \
                   B17_S1(p##5) B17_S1(p##6) B17_S1(p##7) B17_S1(p##8) B17_S1(p##9)
B17_S10(a0)
B17_S10(a1)
B17_S10(a2)
B17_S10(a3)
B17_S10(a4)
B17_S10(a5)
B17_S10(a6)
B17_S10(a7)
B17_S10(a8)
B17_S10(a9)
B17_S10(b)
B17_S10(c)
B17_S1(d0)
B17_S1(d1)
B17_S1(d2)
B17_S1(d3)
B17_S1(d4)

Session *g_session;                             // 00fcab34
Random g_random;                                // 01096c68

#define B17_E(n) void Gen_00dbd03c::vf##n() { g_batch17Sink = __LINE__; }
B17_E(01) B17_E(02) B17_E(03) B17_E(04) B17_E(05) B17_E(06) B17_E(07) B17_E(08)
B17_E(10) B17_E(11) B17_E(12) B17_E(13) B17_E(14) B17_E(15) B17_E(16) B17_E(17)
B17_E(18) B17_E(19) B17_E(20) B17_E(21) B17_E(22)
EmitParticle *Gen_00dbd03c::vf09() { g_batch17Sink = 9; return 0; }

txmTEXTURE *vidTEXTURE_MGR::Find(const char *name, unsigned int flags, int create)   // 00765870
{
    g_batch17Sink = name[0] + flags + create;
    return 0;
}
