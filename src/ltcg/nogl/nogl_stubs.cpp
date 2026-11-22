// Link stubs for src/ltcg/batch3_sse.cpp, compiled WITHOUT /GL (listed in src/ltcg/nogl.txt;
// the real functions live in
// non-LTCG modules of the game, so LTCG must not inline them). Not part of any comparison.
#include "../../types/Vec3.h"
#include "../../types/Mat4.h"
#include "../../types/Body.h"
#include "../../types/sockaddr.h"
#include "../../types/fd_set.h"
#include "../../types/timeval.h"


void RotateVec(const Mat4 *mat, Vec3 *v)
{
    v->x = mat->m[0][0];
}

// 00403e00 (src/batch4.cpp), called by src/ltcg/batch4a.cpp
void Normalize(Vec3 *v)
{
    v->x = 1.0f;
}

// 00403810 (src/batch4.cpp) and 0094c8e0, called by src/ltcg/batch4a.cpp
float __stdcall SqrtF(float x)
{
    return x;
}

void Body::GetPosition(Vec3 *out)
{
    out->x = 0.0f;
}

// 004038b0 (src/batch3_sse.cpp), called by src/ltcg/batch4e.cpp
float __stdcall MapRangeClamped(float y0, float y1, float x0, float x1, float x)
{
    return y0 + y1 + x0 + x1 + x;
}

// Called by src/ltcg/batch4d.cpp: 007ba390 and the ws2_32 jump thunks
// (00a95e98 recvfrom, 00a95e74 closesocket, 00a95ebc select, 00a95eb0 __WSAFDIsSet).
void ResendMasterQuery()
{
}

extern "C" int __stdcall recvfrom(int s, char *buf, int len, int flags, sockaddr *from, int *fromlen)
{
    return s + len + flags + (buf != 0) + (from != 0) + (fromlen != 0);
}
extern "C" int __stdcall closesocket(int s)
{
    return s;
}
extern "C" int __stdcall select(int n, fd_set *r, fd_set *w, fd_set *e, const timeval *t)
{
    return n + (r != 0) + (w != 0) + (e != 0) + (t != 0);
}
extern "C" int __stdcall __WSAFDIsSet(unsigned int s, fd_set *set)
{
    return s + (set != 0);
}
