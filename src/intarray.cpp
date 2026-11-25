// IntArray::Insert (0046bba0). Its module was built without /arch:SSE: the capacity
// clamp is jg / mov in the game, while cl emits cmov for it only with /arch:SSE.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include <string.h>
#include "placement_new.h"
#include "types/IntArray.h"

// ---------------------------------------------------------------------------
// IntArray (a growable int array; the element is copied before the block moves).

// @match 0046bba0 222 ?Insert@IntArray@@ IntArray::Insert
void IntArray::Insert(int index, const int *src, int n)
{
    if (n == 0)
        return;
    if (capacity < count + n) {
        int v = *src;
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
        memmove(&data[index + n], &data[index], (count - index) * sizeof(int));
        for (int i = index; i < index + n; i++)
            new (&data[i]) int(v);
        count += n;
    } else {
        memmove(&data[index + n], &data[index], (count - index) * sizeof(int));
        for (int i = index; i < index + n; i++)
            new (&data[i]) int(*src);
        count += n;
    }
}
