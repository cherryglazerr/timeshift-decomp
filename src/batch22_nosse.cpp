// Batch 22: array template instances from modules built without /arch:SSE (jg / mov clamp).
// @flags /O2 /Ob2 /Oy /GS /Gy
#include <string.h>
#include "placement_new.h"
#include "types/Rec32Array.h"
#include "types/Rec12Array.h"

// @match 00914820 297 ?Insert@Rec32Array@@ Rec32Array::Insert
void Rec32Array::Insert(int index, const Rec32 *src, int n)
{
    if (n == 0)
        return;
    if (capacity < count + n) {
        Rec32 v = *src;
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
        memmove(&data[index + n], &data[index], (count - index) * sizeof(Rec32));
        for (int i = index; i < index + n; i++)
            new (&data[i]) Rec32(v);
    } else {
        memmove(&data[index + n], &data[index], (count - index) * sizeof(Rec32));
        for (int i = index; i < index + n; i++)
            new (&data[i]) Rec32(*src);
    }
    count += n;
}

// @match 009a2190 239 ?InsertRange@Rec12Array@@ Rec12Array::InsertRange
void Rec12Array::InsertRange(int index, const Rec12 *src, int n)
{
    if (n == 0)
        return;
    Rec12 *old = data;
    if (capacity < count + n) {
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
    }
    if (src >= old && src < old + count)
        src += data - old;
    memmove(&data[index + n], &data[index], (count - index) * sizeof(Rec12));
    for (int i = index; i < index + n; i++, src++)
        new (&data[i]) Rec12(*src);
    count += n;
}
