// Link stubs for src/ltcg/batch3_sse.cpp, compiled WITHOUT /GL (listed in src/ltcg/nogl.txt;
// the real functions live in
// non-LTCG modules of the game, so LTCG must not inline them). Not part of any comparison.

struct Vec3 { float x, y, z; };
struct Mat4 { float m[4][4]; };

void RotateVec(const Mat4 *mat, Vec3 *v)
{
    v->x = mat->m[0][0];
}
