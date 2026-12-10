// Batch 26: instances of the ApArray template (src/types/ApArray.h), from modules built
// without /arch:SSE (jg / mov capacity clamp); explicit instantiations stand for the implicit
// ones of the owners' modules.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include "types/ApArray.h"
#include "types/ApArrayItems.h"
#include "types/ApItem8_00980b20.h"
#include "types/ApItem8_009bc3b0.h"

// @match 009a67e0 238 ?Insert@?$ApArray@PAUApItem_009a67e0@@@@ ApArray<ApItem_009a67e0 *>::Insert
template void ApArray<ApItem_009a67e0 *>::Insert(int, ApItem_009a67e0 *const *, int);

// @match 009ab200 238 ?Insert@?$ApArray@PAUApItem_009ab200@@@@ ApArray<ApItem_009ab200 *>::Insert
template void ApArray<ApItem_009ab200 *>::Insert(int, ApItem_009ab200 *const *, int);

// @match 009b92d0 238 ?Insert@?$ApArray@PAUApItem_009b92d0@@@@ ApArray<ApItem_009b92d0 *>::Insert
template void ApArray<ApItem_009b92d0 *>::Insert(int, ApItem_009b92d0 *const *, int);

// @match 009bc250 238 ?Insert@?$ApArray@PAUApItem_009bc250@@@@ ApArray<ApItem_009bc250 *>::Insert
template void ApArray<ApItem_009bc250 *>::Insert(int, ApItem_009bc250 *const *, int);

// @match 00980b20 272 ?Insert@?$ApArray@UApItem8_00980b20@@@@ ApArray<ApItem8_00980b20>::Insert
template void ApArray<ApItem8_00980b20>::Insert(int, const ApItem8_00980b20 *, int);

// @match 009bc3b0 272 ?Insert@?$ApArray@UApItem8_009bc3b0@@@@ ApArray<ApItem8_009bc3b0>::Insert
template void ApArray<ApItem8_009bc3b0>::Insert(int, const ApItem8_009bc3b0 *, int);
