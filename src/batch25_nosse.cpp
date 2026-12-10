// Batch 25: instances of the ApArray template (src/types/ApArray.h), from modules built
// without /arch:SSE (jg / mov capacity clamp); explicit instantiations stand for the implicit
// ones of the owners' modules.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include "types/ApArray.h"
#include "types/ApArrayItems.h"
#include "types/ApItem8_008fb360.h"
#include "types/ApItem8_0095d580.h"
#include "types/ApItem8_00991230.h"
#include "types/ApItem8_00991430.h"

// @match 008fb270 238 ?Insert@?$ApArray@PAUApItem_008fb270@@@@ ApArray<ApItem_008fb270 *>::Insert
template void ApArray<ApItem_008fb270 *>::Insert(int, ApItem_008fb270 *const *, int);

// @match 0095f710 238 ?Insert@?$ApArray@PAUApItem_0095f710@@@@ ApArray<ApItem_0095f710 *>::Insert
template void ApArray<ApItem_0095f710 *>::Insert(int, ApItem_0095f710 *const *, int);

// @match 00964a90 238 ?Insert@?$ApArray@PAUApItem_00964a90@@@@ ApArray<ApItem_00964a90 *>::Insert
template void ApArray<ApItem_00964a90 *>::Insert(int, ApItem_00964a90 *const *, int);

// @match 0097b380 238 ?Insert@?$ApArray@PAUApItem_0097b380@@@@ ApArray<ApItem_0097b380 *>::Insert
template void ApArray<ApItem_0097b380 *>::Insert(int, ApItem_0097b380 *const *, int);

// @match 00980940 238 ?Insert@?$ApArray@PAUApItem_00980940@@@@ ApArray<ApItem_00980940 *>::Insert
template void ApArray<ApItem_00980940 *>::Insert(int, ApItem_00980940 *const *, int);

// @match 00980a30 238 ?Insert@?$ApArray@PAUApItem_00980a30@@@@ ApArray<ApItem_00980a30 *>::Insert
template void ApArray<ApItem_00980a30 *>::Insert(int, ApItem_00980a30 *const *, int);

// @match 00983c20 238 ?Insert@?$ApArray@PAUApItem_00983c20@@@@ ApArray<ApItem_00983c20 *>::Insert
template void ApArray<ApItem_00983c20 *>::Insert(int, ApItem_00983c20 *const *, int);

// @match 00991340 238 ?Insert@?$ApArray@PAUApItem_00991340@@@@ ApArray<ApItem_00991340 *>::Insert
template void ApArray<ApItem_00991340 *>::Insert(int, ApItem_00991340 *const *, int);

// @match 008fb360 272 ?Insert@?$ApArray@UApItem8_008fb360@@@@ ApArray<ApItem8_008fb360>::Insert
template void ApArray<ApItem8_008fb360>::Insert(int, const ApItem8_008fb360 *, int);

// @match 0095d580 272 ?Insert@?$ApArray@UApItem8_0095d580@@@@ ApArray<ApItem8_0095d580>::Insert
template void ApArray<ApItem8_0095d580>::Insert(int, const ApItem8_0095d580 *, int);

// @match 00991230 272 ?Insert@?$ApArray@UApItem8_00991230@@@@ ApArray<ApItem8_00991230>::Insert
template void ApArray<ApItem8_00991230>::Insert(int, const ApItem8_00991230 *, int);

// @match 00991430 272 ?Insert@?$ApArray@UApItem8_00991430@@@@ ApArray<ApItem8_00991430>::Insert
template void ApArray<ApItem8_00991430>::Insert(int, const ApItem8_00991430 *, int);
