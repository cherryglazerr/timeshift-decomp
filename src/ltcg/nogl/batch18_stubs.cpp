// Batch 18: link stubs (no /GL) for code of other modules that the batch18_gl.cpp harness or
// the vtables it instantiates reference.
#include "../../types/Range.h"
#include "../../types/gen/Gen_00988310.h"
#include "../../types/gen/Gen_00dacd70.h"

volatile int g_b18Sink;

void Range::BeginChunk(unsigned short tag, RangeChunk *c) { g_b18Sink = tag + c->size; }   // 004035b0

void Gen_00988310::vf01() { g_b18Sink = 1; }    // 00536290
void Gen_00988310::vf02() { g_b18Sink = 2; }
void Gen_00988310::vf03() { g_b18Sink = 3; }    // 00987270
void Gen_00988310::vf04() { g_b18Sink = 4; }    // 00498160
void Gen_00988310::vf05() { g_b18Sink = 5; }    // 00498170
void Gen_00988310::vf06() { g_b18Sink = 6; }
void Gen_00988310::vf07() { g_b18Sink = 7; }    // 00988c50
// The slot 8 functions are plain-module code (src/batch18.cpp); the gen6 harness constructs
// Gen_00dacd70, so its vtable needs them in this link too.
void Gen_00988310::vf08(Range *r) { g_b18Sink = r->start; }      // 00988a40
void Gen_00dacd70::vf08(Range *r) { g_b18Sink = r->end; }        // 00989510
