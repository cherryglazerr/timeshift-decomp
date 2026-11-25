// m3dOBB (vtable 00da78cc): oriented box methods (plain build).
#include "types/m3dOBB.h"

// Near (batch13, 4 runs): 19 of 172 bytes differ. The game loads the 0.5 constant
// before size.x, and stores out.x, then computes y and z before storing them; ours
// stores each component as soon as it is computed. A Vec3 expression spills
// temporaries (232 bytes) and a Vec3 constructor for the result is worse (204).
// @near 00629b90 176 ?GetCenter@m3dOBB@@ m3dOBB::GetCenter
void m3dOBB::GetCenter(Vec3 *out) const
{
    float h = size.x * 0.5f;
    float x = axis[0].x * h + origin.x;
    float y = axis[0].y * h + origin.y;
    float z = axis[0].z * h + origin.z;
    h = size.y * 0.5f;
    x = axis[1].x * h + x;
    y = axis[1].y * h + y;
    z = axis[1].z * h + z;
    h = size.z * 0.5f;
    out->x = axis[2].x * h + x;
    out->y = axis[2].y * h + y;
    out->z = axis[2].z * h + z;
}
