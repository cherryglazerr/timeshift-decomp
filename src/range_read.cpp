// Range::Read (00933680). The unsigned min of the copy size is a branch in the game; cl emits
// cmov for it only with /arch:SSE, so this module is built without /arch:SSE /fp:fast (like
// IntArray::Insert 0046bba0).
// @flags /O2 /Ob2 /Oy /GS /Gy
#include <string.h>
#include "types/Range.h"

void __fastcall SwapBytes(void *p, int size, int elemSize);     // 009ca890 (placeholder name)

// ---------------------------------------------------------------------------
// Read size bytes (byte-swapped in elements of align bytes when bit 5 is set). Unbuffered
// streams read through slot 7; buffered ones copy from the page and refill it, keeping the 16
// bytes before the position. Reading past the end sets 0x80 and reads less.

// (near, parked: same control flow and size class; without /arch:SSE the copy-size min is a
// branch as in the game. Left: the game compares start + size with end in memory and reloads
// both after setting bit 7, and keeps the count left in ebp and the destination in ebx; ours
// keeps end in eax and swaps ebp/ebx. Unsigned positions and a bitfield flag store did not
// change it. 4 attempts.)
// 00933680 342 ?Read@Range@@ Range::Read
void Range::Read(void *p, int size, int align)
{
    if (!page) {
        vf07(p, size);
        start += size;
    } else {
        if (start + size > end) {
            overflow = 1;
            size = end - start;
        }
        int left = size;
        if (left <= 0)
            return;
        unsigned char *dst = (unsigned char *)p;
        for (;;) {
            RangePage *pg = page;
            if (start >= pg->base && start < pg->base + pg->len) {
                unsigned int n = pg->base + pg->len - start;
                if ((unsigned int)left < n)
                    n = left;
                memcpy(dst, &pg->buf[start - pg->base], n);
                start += n;
                left -= n;
                dst += n;
            }
            if (left == 0)
                break;
            pg = page;
            int keep = 0;
            if (start >= pg->base + 16 && start <= pg->base + pg->len) {
                memcpy(pg->buf, &pg->buf[start - pg->base - 16], 16);
                keep = 16;
            }
            page->base = start - keep;
            page->len = page->cap < end - page->base ? page->cap : end - page->base;
            vf06(start);
            vf07(&page->buf[keep], page->len - keep);
        }
    }
    if (IsBit5())
        SwapBytes(p, size, align);
}
