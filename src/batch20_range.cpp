// Batch 20: Range::ReadMatrices on its own. It loads the module's named 1.0f (g_one,
// 00d1d5d4); in a file that also uses a 1.0f literal, cl folds the named constant into the
// shared __real@3f800000 (batch20.cpp's InputDevice::vf08 did).
#include "types/Range.h"
#include "types/ScaledArray.h"
#include "ap_alloc.h"

static const float g_one = 1.0f;               // 00d1d5d4 (named const, as in batch18.cpp)

// @match 00933850 128 ?ReadMatrices@Range@@ Range::ReadMatrices
void Range::ReadMatrices(Mat4 *m, int n)
{
    for (int i = 0; i < n; i++) {
        Read(m[i].m[0], 12, 4);
        m[i].m[0][3] = 0.0f;
        Read(m[i].m[1], 12, 4);
        m[i].m[1][3] = 0.0f;
        Read(m[i].m[2], 12, 4);
        m[i].m[2][3] = 0.0f;
        Read(m[i].m[3], 12, 4);
        m[i].m[3][3] = g_one;
    }
}

// ---------------------------------------------------------------------------
// 0093d340: empty the array (free its block) and set both scale sets to 1 (uses g_one too).

// @match 0093d340 102 ?Reset@ScaledArray@@ ScaledArray::Reset
void ScaledArray::Reset()
{
    count = 0;
    if (capacity) {
        data = apRealloc(data, 0, 0, 0);
        capacity = 0;
    }
    for (int i = 0; i < 5; i++) {
        unk_20[i] = g_one;
        unk_0c[i] = g_one;
    }
}
