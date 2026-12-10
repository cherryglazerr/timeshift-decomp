// Batch 23: instances of the ApArray template (src/types/ApArray.h), from modules built
// without /arch:SSE (jg / mov capacity clamp). Each instance is the same template code; the
// explicit instantiations stand for the implicit ones the owners' modules made.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include "types/ApArray.h"
#include "types/ApArrayItems.h"
#include "types/ApItem8_008fe2a0.h"
#include "types/ApItem64_00971e30.h"

// @match 00913700 238 ?Insert@?$ApArray@PAUApItem_00913700@@@@ ApArray<ApItem_00913700 *>::Insert
template void ApArray<ApItem_00913700 *>::Insert(int, ApItem_00913700 *const *, int);

// @match 00914cc0 238 ?Insert@?$ApArray@PAUApItem_00914cc0@@@@ ApArray<ApItem_00914cc0 *>::Insert
template void ApArray<ApItem_00914cc0 *>::Insert(int, ApItem_00914cc0 *const *, int);

// @match 0091e380 238 ?Insert@?$ApArray@PAUApItem_0091e380@@@@ ApArray<ApItem_0091e380 *>::Insert
template void ApArray<ApItem_0091e380 *>::Insert(int, ApItem_0091e380 *const *, int);

// @match 00922250 238 ?Insert@?$ApArray@PAUApItem_00922250@@@@ ApArray<ApItem_00922250 *>::Insert
template void ApArray<ApItem_00922250 *>::Insert(int, ApItem_00922250 *const *, int);

// @match 00926a50 238 ?Insert@?$ApArray@PAUApItem_00926a50@@@@ ApArray<ApItem_00926a50 *>::Insert
template void ApArray<ApItem_00926a50 *>::Insert(int, ApItem_00926a50 *const *, int);

// @match 0099fb10 238 ?Insert@?$ApArray@PAUApItem_0099fb10@@@@ ApArray<ApItem_0099fb10 *>::Insert
template void ApArray<ApItem_0099fb10 *>::Insert(int, ApItem_0099fb10 *const *, int);

// @match 008fe2a0 272 ?Insert@?$ApArray@UApItem8_008fe2a0@@@@ ApArray<ApItem8_008fe2a0>::Insert
template void ApArray<ApItem8_008fe2a0>::Insert(int, const ApItem8_008fe2a0 *, int);

// @match 00971e30 210 ?InsertRange@?$ApArray@UApItem64_00971e30@@@@ ApArray<ApItem64_00971e30>::InsertRange
template void ApArray<ApItem64_00971e30>::InsertRange(int, const ApItem64_00971e30 *, int);
