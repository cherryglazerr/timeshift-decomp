// Elem48Array::Insert (00939500): the 48-byte instance of the array template IntArray
// uses (0046bba0). Its module was built without /arch:SSE, like IntArray's: the capacity
// clamp is jg / mov in the game, while cl emits cmov for it only with /arch:SSE.
// @flags /O2 /Ob2 /Oy /GS /Gy
#include <string.h>
#include "placement_new.h"
#include "types/Elem48Array.h"

// @match 00939500 313 ?Insert@Elem48Array@@ Elem48Array::Insert
void Elem48Array::Insert(int index, const Elem48 *src, int n)
{
    if (n == 0)
        return;
    if (capacity < count + n) {
        Elem48 v = *src;
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
        memmove(&data[index + n], &data[index], (count - index) * sizeof(Elem48));
        for (int i = index; i < index + n; i++)
            new (&data[i]) Elem48(v);
    } else {
        memmove(&data[index + n], &data[index], (count - index) * sizeof(Elem48));
        for (int i = index; i < index + n; i++)
            new (&data[i]) Elem48(*src);
    }
    count += n;                                 // shared: with a count update in each branch
                                                // cl keeps this in ebx, the game in ebp (batch23)
}
