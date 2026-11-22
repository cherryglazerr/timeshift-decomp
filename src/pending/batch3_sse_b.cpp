// PENDING: matches exactly only with /arch:SSE /fp:fast (see batch3_sse.cpp).
// Separate file because MapRange must not be visible here (in the game it is not inlined).

float __stdcall MapRange(float y0, float y1, float x0, float x1, float x);   // 00403830

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// ---------------------------------------------------------------------------
// 00619070: remap, or the midpoint of [y0,y1] when the source range is empty.

// @match 00619070 106 ?MapRangeSafe@@ MapRangeSafe
float __stdcall MapRangeSafe(float y0, float y1, float x0, float x1, float x)
{
    if (FAbs(x1 - x0) < 1e-6f)
        return (y0 + y1) * 0.5f;
    return MapRange(y0, y1, x0, x1, x);
}
