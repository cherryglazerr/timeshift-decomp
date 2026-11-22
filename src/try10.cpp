// Tenth: SSE intrinsic version of the float square root at 00403810 (32 bytes).
// Original: push ebp / mov ebp,esp / and esp,-16 / sub esp,16 / movss xmm0,[ebp+8] / sqrtss xmm0,xmm0 /
//           movss [esp],xmm0 / fld [esp] / mov esp,ebp / pop ebp / ret 4
#include <xmmintrin.h>

// @match 00403810 32 Sqrt3@@ Sqrt3
// (_mm_cvtss_f32 is not in the VS2005 headers; _mm_store_ss does the same.)
float __stdcall Sqrt3(float x) { float r; _mm_store_ss(&r, _mm_sqrt_ss(_mm_set_ss(x))); return r; }
