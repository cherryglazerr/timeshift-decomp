// Link stubs for src/pending/ltcg_sse, compiled WITHOUT /GL (the real functions live in
// non-LTCG modules of the game, so LTCG must not inline them). Not part of any comparison.

struct Vec3 { float x, y, z; };
struct Mat4 { float m[4][4]; };

void RotateVec(const Mat4 *mat, Vec3 *v)
{
    v->x = mat->m[0][0];
}
