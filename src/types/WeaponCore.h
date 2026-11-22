#ifndef TYPES_WEAPONCORE_H
#define TYPES_WEAPONCORE_H
#include "WeaponBody.h"
#include "Object.h"


// WeaponBody fills 0..0x303, so WeaponCore's own vbptr lands at +0x304.
struct WeaponCore : WeaponBody, virtual Object {
};

#endif
