// Whole-program + SSE: these match only when built with /GL and /arch:SSE /fp:fast and
// linked with /LTCG. RotateVec comes from nogl/nogl_stubs.cpp, compiled without /GL
// (listed in nogl.txt), so LTCG cannot inline it.
// Names are placeholders.
#include <string.h>
#include "../types/Vec3.h"
#include "../types/Mat4.h"
#include "../types/QuantTable.h"
#include "../types/NetStatus.h"
#include "../types/NetClient.h"
#include "../types/Mat3.h"
#include "../types/HeadingCtl.h"
#include "../types/harness/SseRoots.h"
#include "../types/gen/Gen_00d9bcb8.h"
#include "../placement_new.h"


// ---------------------------------------------------------------------------
// 00630890 / 00630b00: the network quantisation table. LTCG propagated `this`
// (the one global instance) into both functions, so they address it directly.

// @match 00630890 190 ??0QuantTable@@ QuantTable::QuantTable
QuantTable::QuantTable()
{
    Setup();
}

// @match 00630b00 269 ?Setup@QuantTable@@ QuantTable::Setup
void QuantTable::Setup()
{
    pos.Init(-6000.0f, 6000.0f, 17);
    ang.Init(-3000.0f, 3000.0f, 14);
    vel.Init(-6000.0f, 6000.0f, 17);
}

QuantTable g_quant;                             // 01096c70

// ---------------------------------------------------------------------------
// 0064f3d0 / 0064f5d0: error text for the network UI.

extern NetStatus *g_netStatus;                  // 01096160

extern NetClient *g_netClient;                  // 00fcaba8

// this in eax
// @match 0064f3d0 148 ?GetErrorText@NetClient@@ NetClient::GetErrorText
const char *NetClient::GetErrorText()
{
    if (conn->HasFailed())
        return conn->GetFailText();
    if (conn->IsClosed())
        return conn->GetCloseText();
    if (g_netStatus && g_netStatus->HasError())
        return g_netStatus->GetErrorText();
    if (timeLeft < 0.0f) {
        if (strcmp(errorText, "") == 0)
            return "UI_NET_ERR_CONNECT_TIMEOUT";
        return errorText;
    }
    return conn->GetCloseText();
}

// @match 0064f5d0 104 ?GetNetErrorText@@ GetNetErrorText
const char *GetNetErrorText()
{
    NetClient *c = g_netClient;
    if (!c->conn)
        return "UI_NET_ERR_INTERNAL_ERROR";
    if (c->conn->IsClosed() || c->conn->HasFailed())
        return c->GetErrorText();
    if (c->timeLeft < 0.0f)
        return c->GetErrorText();
    const char *text = c->errorText;
    if (strcmp(text, "") == 0)
        text = "UI_NET_ERR_CONNECTION_LOST";
    return text;
}

// ---------------------------------------------------------------------------
// 00635220: out = this * b for 3x3 matrices, through a temporary when out aliases
// an input (this in eax). status.csv lists 165 bytes; the function is 172.

// @match 00635220 172 ?Mul@Mat3@@ Mat3::Mul
void Mat3::Mul(const Mat3 &b, Mat3 &out) const
{
    Mat3 tmp;
    Mat3 *r = (this == &out || &b == &out) ? &tmp : &out;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            r->m[i][j] = 0.0f;
            for (int k = 0; k < 3; k++)
                r->m[i][j] += m[i][k] * b.m[k][j];
        }
    if (this == &out || &b == &out)
        out = tmp;
}

// ---------------------------------------------------------------------------
// 00572e40: point the target along the base direction with z = h, in the target's
// frame (this in esi). Matches only when its caller keeps the stack 8-aligned;
// otherwise LTCG adds an `and esp,-8` frame.

void RotateVec(const Mat4 *mat, Vec3 *v);       // 004041f0 (nogl_stubs.cpp)
extern Vec3 g_baseDir;                          // 01095f64

// @match 00572e40 104 ?SetHeading@HeadingCtl@@ HeadingCtl::SetHeading
void HeadingCtl::SetHeading(float h)
{
    if (target) {
        Mat4 m;
        target->GetTransform(&m);
        Vec3 v = g_baseDir;
        v.z = h;
        RotateVec(&m, &v);
        target->SetDirection(&v);
    }
}

// ---------------------------------------------------------------------------
// 00571790 (batch16): constructor of the class with vtable 00d9bcb8 (this in eax).

// @match 00571790 170 ??0Gen_00d9bcb8@@ Gen_00d9bcb8::Gen_00d9bcb8
Gen_00d9bcb8::Gen_00d9bcb8()
    : unk_04(0), unk_08(0.0f, 0.0f, 0.0f), unk_2c(0), unk_40(0), unk_294(1.0f, 0.0f, 0.0f), unk_2a4(0),
      unk_2a8(g_baseDir), unk_2b4(0), unk_2b8(0), unk_2bc(0), unk_2c0(0), unk_2c4(0), unk_2c8(0)
{
    for (int i = 0; i < 4; i++) {
        unk_30[i] = 0;
        unk_18[i] = 0;
    }
}

// ---------------------------------------------------------------------------
// batch27: the destructor (out of line, no caller) and the scalar deleting destructor, which
// inlines it and frees through 007f5290 with the pointer in eax.

// @match 00571860 7 ??1Gen_00d9bcb8@@ Gen_00d9bcb8::~Gen_00d9bcb8
Gen_00d9bcb8::~Gen_00d9bcb8()
{
}

// @match 00571840 29 ??_GGen_00d9bcb8@@ Gen_00d9bcb8::`scalar deleting destructor'

// ---- definitions the link needs (not part of the comparison) ----

NetStatus *g_netStatus;
NetClient *g_netClient;
Vec3 g_baseDir;

void SseRoots::Go()
{
    volatile double h = 1.0;                    // gives Go an 8-aligned frame
    GetNetErrorText();
    a.Mul(b, c);
    heading.SetHeading((float)h);
}

typedef void (SseRoots::*FnSseRoots)();
volatile FnSseRoots g_rootSse = &SseRoots::Go;

void *volatile g_gen00d9bcb8Buf[2];

void LTCG_ROOTS_batch3_sse()
{
    (((SseRoots *)0)->*g_rootSse)();
    new (g_gen00d9bcb8Buf[0]) Gen_00d9bcb8;
    new (g_gen00d9bcb8Buf[1]) Gen_00d9bcb8;
}
