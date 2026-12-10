// Batch 28 (plain modules; stopped early, see scratch\batch28_report.txt): L-family siblings.
#include "types/L.h"
#include "types/Vec3.h"

extern Vec3 g_lightPos;                         // 00ecf5fc (placeholder name)
static const float g_lightEps = 1e-6f;          // 00d1f990 (named const of its module, like
                                                // g_mapEps 00d1f478 and g_scaleEps 00d1f45c)

inline float FAbs(float f)
{
    *(unsigned int *)&f &= 0x7fffffff;
    return f;
}

// ---------------------------------------------------------------------------
// L::Detach: take the node out of its sibling ring (fixing the parent's first child) and out of
// the scene's node table; the scene root is cleared for a node without a parent.

// @match 00960040 157 ?Detach@L@@ L::Detach
void L::Detach()
{
    if (prev == this) {
        if (parent)
            parent->children = 0;
    } else {
        next->prev = prev;
        prev->next = next;
        if (parent && parent->children == this)
            parent->children = next;
    }
    if (scene) {
        short k = sceneIndex;
        if (k >= 0 && k < scene->count)
            scene->nodes[k] = 0;
        if (parent == 0)
            scene->root = 0;
    }
    prev = this;
    next = this;
    parent = 0;
    scene = 0;
    unk_c6 = -1;
}

// ---------------------------------------------------------------------------
// 009871e0: store a new light position unless it is within 1e-6 of the current one on every
// axis; returns whether it changed. The inline NearlyEqual helper (true / false returns) gives
// the game's block order; the same test written inline puts `return 0` first.

inline bool NearlyEqual(const Vec3 &a, const Vec3 &b)
{
    if (FAbs(a.x - b.x) < g_lightEps && FAbs(a.y - b.y) < g_lightEps && FAbs(a.z - b.z) < g_lightEps)
        return true;
    return false;
}

// @match 009871e0 129 ?SetLightPos@@ SetLightPos
int __fastcall SetLightPos(const Vec3 *v)
{
    if (!NearlyEqual(g_lightPos, *v)) {
        g_lightPos = *v;
        return 1;
    }
    return 0;
}
