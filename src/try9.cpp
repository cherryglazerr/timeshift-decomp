// Ninth: tests whether SSE flags are in use. Original at 00403810 (32 bytes):
//   push ebp / mov ebp,esp / and esp,0FFFFFFF0h / sub esp,10h / movss xmm0,[ebp+8] / sqrtss xmm0,xmm0 /
//   movss [esp],xmm0 / fld [esp] / mov esp,ebp / pop ebp / ret 4
// i.e. a float square root using SSE, returned on the x87 stack.
#include <math.h>

// @match 00403810 32 Sqrt1@@ Sqrt1
float __stdcall Sqrt1(float x) { return sqrtf(x); }

// @match 00403810 32 Sqrt2@@ Sqrt2
float __stdcall Sqrt2(float x) { return (float)sqrt((double)x); }
