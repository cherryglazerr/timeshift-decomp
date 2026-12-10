// Batch 24: instances of the ApArray template (src/types/ApArray.h), from modules built
// without /arch:SSE (jg / mov capacity clamp); explicit instantiations stand for the implicit
// ones of the owners' modules.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include "types/ApArray.h"
#include "types/ApArrayItems.h"
#include "types/ApItem8_008fe3b0.h"
#include "types/ApItem8_00903270.h"
#include "types/ApItem8_00920000.h"
#include "types/ApItem12_00903380.h"
#include "types/ApItem12_0090a550.h"
#include "types/SslParamArray.h"
#include "types/ReArray.h"

// @match 009366e0 238 ?Insert@?$ApArray@PAUApItem_009366e0@@@@ ApArray<ApItem_009366e0 *>::Insert
template void ApArray<ApItem_009366e0 *>::Insert(int, ApItem_009366e0 *const *, int);

// @match 009367d0 238 ?Insert@?$ApArray@PAUApItem_009367d0@@@@ ApArray<ApItem_009367d0 *>::Insert
template void ApArray<ApItem_009367d0 *>::Insert(int, ApItem_009367d0 *const *, int);

// @match 00947b10 238 ?Insert@?$ApArray@PAUApItem_00947b10@@@@ ApArray<ApItem_00947b10 *>::Insert
template void ApArray<ApItem_00947b10 *>::Insert(int, ApItem_00947b10 *const *, int);

// @match 00948200 238 ?Insert@?$ApArray@PAUApItem_00948200@@@@ ApArray<ApItem_00948200 *>::Insert
template void ApArray<ApItem_00948200 *>::Insert(int, ApItem_00948200 *const *, int);

// @match 008fe3b0 272 ?Insert@?$ApArray@UApItem8_008fe3b0@@@@ ApArray<ApItem8_008fe3b0>::Insert
template void ApArray<ApItem8_008fe3b0>::Insert(int, const ApItem8_008fe3b0 *, int);

// @match 00903270 272 ?Insert@?$ApArray@UApItem8_00903270@@@@ ApArray<ApItem8_00903270>::Insert
template void ApArray<ApItem8_00903270>::Insert(int, const ApItem8_00903270 *, int);

// @match 00920000 203 ?InsertRange@?$ApArray@UApItem8_00920000@@@@ ApArray<ApItem8_00920000>::InsertRange
template void ApArray<ApItem8_00920000>::InsertRange(int, const ApItem8_00920000 *, int);

// @match 00903380 336 ?Insert@?$ApArray@UApItem12_00903380@@@@ ApArray<ApItem12_00903380>::Insert
template void ApArray<ApItem12_00903380>::Insert(int, const ApItem12_00903380 *, int);

// @match 0090a550 336 ?Insert@?$ApArray@UApItem12_0090a550@@@@ ApArray<ApItem12_0090a550>::Insert
template void ApArray<ApItem12_0090a550>::Insert(int, const ApItem12_0090a550 *, int);

// A ReArray instance (out-of-line Realloc, as IntArray), not ApArray.
// @match 004ebb70 112 ?Resize@?$ReArray@PAUApItem_004ebb70@@@@ ReArray<ApItem_004ebb70 *>::Resize
template void ReArray<ApItem_004ebb70 *>::Resize(int, ApItem_004ebb70 *const *);

// The hand-written SslParamArray (batch21) is another copy of the template; its InsertRange is
// the template's InsertRange body.
// @match 0090f2f0 203 ?InsertRange@SslParamArray@@ SslParamArray::InsertRange
void SslParamArray::InsertRange(int index, const SslParam *src, int n)
{
    if (n == 0)
        return;
    SslParam *old = data;
    if (capacity < count + n) {
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
    }
    if (src >= old && src < old + count)
        src += data - old;
    memmove(&data[index + n], &data[index], (count - index) * sizeof(SslParam));
    for (int i = index; i < index + n; i++, src++)
        new (&data[i]) SslParam(*src);
    count += n;
}
