// Batch 20: array template instances from modules built without /arch:SSE (the capacity
// clamp is jg / mov, as in IntArray::Insert 0046bba0).
// @flags /O2 /Ob2 /Oy /GS /Gy
#include <string.h>
#include "placement_new.h"
#include "types/SslPtrArray.h"
#include "types/IntArray.h"

// @match 00798da0 112 ?Resize@IntArray@@ IntArray::Resize
void IntArray::Resize(int n, const int *fill)
{
    if (n < count) {
        // (int elements: nothing to destroy)
    } else if (n > count) {
        if (n > capacity) {
            int v = *fill;
            SetCapacity(n);
            for (int i = count; i < n; i++)
                new (&data[i]) int(v);
        } else {
            for (int i = count; i < n; i++)
                new (&data[i]) int(*fill);
        }
    }
    count = n;
}

// @match 0090fcc0 238 ?Insert@SslPtrArray@@ SslPtrArray::Insert
void SslPtrArray::Insert(int index, void *const *src, int n)
{
    if (n == 0)
        return;
    if (capacity < count + n) {
        void *v = *src;
        int cap = capacity * 2;
        if (cap <= count + n)
            cap = count + n;
        SetCapacity(cap);
        memmove(&data[index + n], &data[index], (count - index) * sizeof(void *));
        for (int i = index; i < index + n; i++)
            new (&data[i]) void *(v);
        count += n;
    } else {
        memmove(&data[index + n], &data[index], (count - index) * sizeof(void *));
        for (int i = index; i < index + n; i++)
            new (&data[i]) void *(*src);
        count += n;
    }
}
