// Batch 21: array template instances from modules built without /arch:SSE (jg / mov clamp).
// @flags /O2 /Ob2 /Oy /GS /Gy
#include <string.h>
#include "placement_new.h"
#include "types/SslPtrArray.h"
#include "types/SslParamArray.h"
#include "types/Rec32Array.h"

// @match 00914740 210 ?InsertRange@Rec32Array@@ Rec32Array::InsertRange
void Rec32Array::InsertRange(int index, const Rec32 *src, int n)
{
    if (n == 0)
        return;
    Rec32 *old = data;
    if (capacity < count + n) {
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
    }
    if (src >= old && src < old + count)
        src += data - old;
    memmove(&data[index + n], &data[index], (count - index) * sizeof(Rec32));
    for (int i = index; i < index + n; i++, src++)
        new (&data[i]) Rec32(*src);
    count += n;
}

// @match 0090f3c0 272 ?Insert@SslParamArray@@ SslParamArray::Insert
void SslParamArray::Insert(int index, const SslParam *src, int n)
{
    if (n == 0)
        return;
    if (capacity < count + n) {
        SslParam v = *src;
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
        memmove(&data[index + n], &data[index], (count - index) * sizeof(SslParam));
        for (int i = index; i < index + n; i++)
            new (&data[i]) SslParam(v);
    } else {
        memmove(&data[index + n], &data[index], (count - index) * sizeof(SslParam));
        for (int i = index; i < index + n; i++)
            new (&data[i]) SslParam(*src);
    }
    count += n;
}

// @match 0090fbf0 198 ?InsertRange@SslPtrArray@@ SslPtrArray::InsertRange
void SslPtrArray::InsertRange(int index, void *const *src, int n)
{
    if (n == 0)
        return;
    void **old = data;
    if (capacity < count + n) {
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
    }
    if (src >= old && src < old + count)
        src += data - old;
    memmove(&data[index + n], &data[index], (count - index) * sizeof(void *));
    for (int i = index; i < index + n; i++, src++)
        new (&data[i]) void *(*src);
    count += n;
}
