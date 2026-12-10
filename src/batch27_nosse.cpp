// Batch 27: instances of the ApArray template (src/types/ApArray.h), from modules built
// without /arch:SSE (jg / mov capacity clamp); explicit instantiations stand for the implicit
// ones of the owners' modules. Their status sizes were corrected (status.py size) to end at
// the final `ret 0Ch`.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include "types/ApArray.h"
#include "types/ApItem8_00960da0.h"
#include "types/ApItem8_009610c0.h"
#include "types/ApItem8_00990e70.h"
#include "types/ApItem12_009480b0.h"
#include "types/ApItem12_009a2460.h"
#include "types/ApItem12_009a2720.h"

// @match 00960da0 203 ?InsertRange@?$ApArray@UApItem8_00960da0@@@@ ApArray<ApItem8_00960da0>::InsertRange
template void ApArray<ApItem8_00960da0>::InsertRange(int, const ApItem8_00960da0 *, int);

// @match 009610c0 203 ?InsertRange@?$ApArray@UApItem8_009610c0@@@@ ApArray<ApItem8_009610c0>::InsertRange
template void ApArray<ApItem8_009610c0>::InsertRange(int, const ApItem8_009610c0 *, int);

// @match 00990e70 203 ?InsertRange@?$ApArray@UApItem8_00990e70@@@@ ApArray<ApItem8_00990e70>::InsertRange
template void ApArray<ApItem8_00990e70>::InsertRange(int, const ApItem8_00990e70 *, int);

// @match 009480b0 336 ?Insert@?$ApArray@UApItem12_009480b0@@@@ ApArray<ApItem12_009480b0>::Insert
template void ApArray<ApItem12_009480b0>::Insert(int, const ApItem12_009480b0 *, int);

// @match 009a2460 336 ?Insert@?$ApArray@UApItem12_009a2460@@@@ ApArray<ApItem12_009a2460>::Insert
template void ApArray<ApItem12_009a2460>::Insert(int, const ApItem12_009a2460 *, int);

// @match 009a2720 336 ?Insert@?$ApArray@UApItem12_009a2720@@@@ ApArray<ApItem12_009a2720>::Insert
template void ApArray<ApItem12_009a2720>::Insert(int, const ApItem12_009a2720 *, int);
