// Tenth: SSE intrinsic version of the float square root at 00403810 (32 bytes).
// Original: push ebp / mov ebp,esp / and esp,-16 / sub esp,16 / movss xmm0,[ebp+8] / sqrtss xmm0,xmm0 /
//           movss [esp],xmm0 / fld [esp] / mov esp,ebp / pop ebp / ret 4
#include <xmmintrin.h>

// @match 00403810 32 Sqrt3@@ Sqrt3
float __stdcall Sqrt3(float x) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x))); }
