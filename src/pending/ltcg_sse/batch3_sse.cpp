// PENDING (whole-program + SSE): these match only when built with /GL and /arch:SSE /fp:fast
// and linked with /LTCG. The repo's LTCG build uses the locked project flags (no SSE), so
// this folder is outside src/ltcg on purpose. Checked on 2026-11-22 with a scratch copy of
// the LTCG build that adds /arch:SSE /fp:fast (and compiles nogl_stubs.cpp without /GL).
// Names are placeholders.
#include <string.h>
#include "../../vpad.h"

struct Vec3 { float x, y, z; };
struct Mat4 { float m[4][4]; };

// ---------------------------------------------------------------------------
// 00630890 / 00630b00: the network quantisation table. LTCG propagated `this`
// (the one global instance) into both functions, so they address it directly.

struct Quant {
    float min, max;
    int qmin, qmax;
    float half, scale, offset, inv;
    Quant() : min(0), max(0), qmin(0), qmax(0), half(0), scale(0), offset(0), inv(0) {}
    void Init(float mn, float mx, int bits)
    {
        min = mn;
        max = mx;
        qmin = 0;
        qmax = (1 << bits) - 1;
        half = qmax * 0.5f;
        scale = half / mx;
        offset = mn;
        inv = mx / half;
    }
};

struct QuantTable {
    Quant pos, ang, vel;
    QuantTable();
    void Setup();
};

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

struct NetConn {
    VPAD10(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4)
    virtual int HasFailed();                    // +0x3c
    virtual const char *GetFailText();          // +0x40
    VPAD10(c) VPAD10(d) VPAD1(e0) VPAD1(e1) VPAD1(e2)
    virtual int IsClosed();                     // +0xa0
    virtual const char *GetCloseText();         // +0xa4
};

struct NetStatus {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual int HasError();                     // +0x0c
    virtual const char *GetErrorText();         // +0x10
};
extern NetStatus *g_netStatus;                  // 01096160

struct NetClient {
    char pad[0x2c];
    NetConn *conn;                              // +0x2c
    char pad30[0xc8 - 0x30];
    float timeLeft;                             // +0xc8
    char pad0cc[0x158 - 0xcc];
    char errorText[64];                         // +0x158
    const char *GetErrorText();
};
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

struct Mat3 {
    float m[3][3];
    void Mul(const Mat3 &b, Mat3 &out) const;
};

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

struct HeadingTarget {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4) VPAD1(a5)
    virtual void GetTransform(Mat4 *m);         // +0x18
    VPAD1(b7) VPAD1(b8) VPAD1(b9) VPAD1(c0) VPAD1(c1)
    virtual void SetDirection(const Vec3 *d);   // +0x30
};

struct HeadingCtl {
    char pad[0x14];
    HeadingTarget *target;                      // +0x14
    void SetHeading(float h);
};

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

// ---- definitions the link needs (not part of the comparison) ----

NetStatus *g_netStatus;
NetClient *g_netClient;
Vec3 g_baseDir;

struct SseRoots {
    Mat3 a, b, c;
    HeadingCtl heading;
    void Go();
};

void SseRoots::Go()
{
    volatile double h = 1.0;                    // gives Go an 8-aligned frame
    GetNetErrorText();
    a.Mul(b, c);
    heading.SetHeading((float)h);
}

typedef void (SseRoots::*FnSseRoots)();
volatile FnSseRoots g_rootSse = &SseRoots::Go;

void LTCG_ROOTS_batch3_sse()
{
    (((SseRoots *)0)->*g_rootSse)();
}
