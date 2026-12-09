// Batch 20: functions of 100-300 bytes in plain modules, each started from tools\brief.py.
#include <string.h>
#include "types/L.h"
#include "types/InputDevice.h"
#include "types/DIPROPDWORD.h"
#include "types/Range.h"
#include "types/gen/Gen_00d1e5d8.h"
#include "types/KeyTimeArray.h"
#include "types/vidRENDERER.h"

extern vidRENDERER *g_vidRenderer;              // 010363ec

// ---------------------------------------------------------------------------
// L: take back a shared stream (copy it into an owned block), next to batch19's UnshareRow3

// @match 00985230 132 ?UnshareFaces@L@@ L::UnshareFaces
int L::UnshareFaces()
{
    if (!p)
        return 0;
    if (!(flags.bits & 1))
        return 1;
    Touch();
    flags.Clear(1);
    unsigned short *shared = p->q->indices;
    if (shared) {
        Touch();
        p->q->indices = 0;
        if (!ResizeFaces(unk_10))
            return 0;
        memcpy(p->q->indices, shared, unk_10 * 6);
    }
    return 1;
}

// @match 00985630 172 ?UnshareRow@L@@ L::UnshareRow
int L::UnshareRow(unsigned int i)
{
    if (p) {
        if (i <= 2) {
            if (flags.bits & (0x1000 << i)) {
                Touch();
                flags.Clear(0x1000 << i);
                int *shared = p->q->rows[i];
                if (shared) {
                    SetRow(i, 0);
                    if (!ResizeRow(i, unk_14))
                        return 0;
                    memcpy(p->q->rows[i], shared, unk_14 * 4);
                }
                p->slots[2 + i].Reset();
            }
            return 1;
        }
    }
    return 0;
}

// @match 00985ec0 216 ?UnshareBuf@L@@ L::UnshareBuf
int L::UnshareBuf(unsigned int i)
{
    if (p) {
        if (i <= 4) {
            if (!(flags.bits & (0x8000 << i)))
                return 1;
            Touch();
            flags.Clear(0x8000 << i);
            void *shared = p->q->bufs[i];
            if (shared) {
                SetBuf(i, 0);
                if (!ResizeBuf(i, unk_14))
                    return 0;
                int stride = 8;
                if (TestFormat(4 << i))
                    stride = 4;
                memcpy(p->q->bufs[i], shared, unk_14 * stride);
            }
            p->slots[5 + i].Reset();
            return 1;
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// _inpINPUT (InputDevice) slots 8 and 15, next to batch11's

#define DIPROP_DEADZONE ((const GUID *)5)

// @match 007bcbb0 148 ?vf08@InputDevice@@ InputDevice::vf08
void InputDevice::vf08(float v)
{
    if (v < 0.0f)
        v = 0.0f;
    else if (v > 1.0f)
        v = 1.0f;
    deadzone = v;
    if (joystick) {
        DIPROPDWORD prop;
        prop.diph.dwSize = sizeof(DIPROPDWORD);
        prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        prop.diph.dwObj = 0;
        prop.diph.dwHow = 0;
        prop.dwData = (DWORD)(v * 10000.0f);
        joystick->SetProperty(DIPROP_DEADZONE, &prop.diph);
    }
}

// @match 007bc860 110 ?vf15@InputDevice@@ InputDevice::vf15
int InputDevice::vf15(int enable)
{
    if (joystick && hasGamepad && (caps & 8)) {
        if (!enable)
            vf11(0.0f, 0.0f, 1);
        rumble = hasGamepad && enable;
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// Range readers, next to batch17's ReadPackedInt

// 009337e0: a zero-terminated string into buf (size bytes); a longer one is cut and the rest
// skipped up to its zero or the end of the stream. (With size <= 0, c is read uninitialised,
// as in the game.)

// @match 009337e0 112 ?ReadString@Range@@ Range::ReadString
void Range::ReadString(char *buf, int size)
{
    char c;
    for (int i = 0; i < size; i++) {
        Read(&c, 1, 1);
        buf[i] = c;
        if (c == 0)
            return;
    }
    buf[size - 1] = 0;
    while (c != 0) {
        if (vf03())
            return;
        Read(&c, 1, 1);
    }
}

// ---------------------------------------------------------------------------
// Gen_00d1e5d8 slots 29, 32, 34, 35 (state capture, save and load of the elements), next to
// batch17's slot 28 and WriteFrame

// @match 00922e50 129 ?vf29@Gen_00d1e5d8@@ Gen_00d1e5d8::vf29
void Gen_00d1e5d8::vf29()
{
    flags = 0;
    if (mode != 1 && mode != 2) {
        flags = 1;
        if (vf07())
            flags |= 2;
    }
    flags |= 4;
    for (int i = 0; i < nodes->info->count; i++) {
        Mat4 *frame = &elems[i].frame;
        vf11(i, frame);
        vf12(i, &elems[i].unk_0c, &elems[i].unk_18);
    }
}

// @match 0092a160 142 ?vf32@Gen_00d1e5d8@@ Gen_00d1e5d8::vf32
void Gen_00d1e5d8::vf32(Range *r, int)
{
    if (!vf06())
        return;
    if (mode == 1 || mode == 2)
        return;
    if (!(flags & 2))
        return;
    for (int i = 0; i < nodes->info->count; i++) {
        Vec3 a, b;
        vf12(i, &a, &b);
        r->Write(&a, sizeof(Vec3), 4);
        r->Write(&b, sizeof(Vec3), 4);
    }
}

// @match 0092a590 129 ?vf34@Gen_00d1e5d8@@ Gen_00d1e5d8::vf34
void Gen_00d1e5d8::vf34(Range *r, int)
{
    if (!vf06())
        return;
    if (mode == 1 || mode == 2)
        return;
    if (!(flags & 2))
        return;
    for (int i = 0; i < nodes->info->count; i++) {
        r->Read(&elems[i].unk_0c, sizeof(Vec3), 4);
        r->Read(&elems[i].unk_18, sizeof(Vec3), 4);
    }
}

// @match 0092a720 112 ?vf35@Gen_00d1e5d8@@ Gen_00d1e5d8::vf35
void Gen_00d1e5d8::vf35(Range *r, int)
{
    unk_10 = 0;
    if (!vf06())
        return;
    unk_14 = 1;
    r->Read(&flags, 1, 1);
    if (flags & 4) {
        for (int i = 0; i < nodes->info->count; i++)
            ReadFrame(r, &elems[i].frame);
    }
}

// ---------------------------------------------------------------------------
// 00965340 Gen_00d1f390 constructor (near, parked without a counted run; scratch builds only):
//     : unk_04(0), unk_08(0), unk_0c(1), unk_10(0) ... unk_40(0), unk_44(g_minusOne), unk_60(0),
//       unk_64(0), unk_68(0), unk_6c(g_baseDir), unk_78(g_baseDir), unk_84(0) {}
// g_minusOne is 00d1d620 = -1.0f, a named const of the module (next to g_half 00d1d618). Every
// store matches; the game stores the vptr first and loads -1.0f right after it. A static const
// is hoisted above the vptr store, an extern const sinks below all member stores (initializer
// list or body). Not declared in the header: an out-of-line constructor would emit the vtable,
// and so the scalar deleting destructor recorded from gen11.cpp, in this file instead.

// @match 009344c0 113 ?ReadQuant@Range@@ Range::ReadQuant
void Range::ReadQuant(float *out, const Quant *q)
{
    unsigned char b;
    Read(&b, 1, 1);
    *out = q->Dequant(b);
}

// @match 009354b0 104 ?WriteQuant@Range@@ Range::WriteQuant
void Range::WriteQuant(float v, const Quant *q)
{
    WriteByte((unsigned char)q->Quantize(v));
}

// ---------------------------------------------------------------------------
// 009630c0: binary search of a sorted KeyTime pointer array.

// @match 009630c0 124 ?Find@KeyTimeArray@@ KeyTimeArray::Find
int KeyTimeArray::Find(KeyTime *const &key, KeyTimeCompare cmp)
{
    int lo = 0;
    int hi = count;
    while (lo != hi) {
        int mid = (lo + hi) >> 1;
        int c = cmp(data[mid], key);
        if (c > 0)
            hi = mid;
        else if (c < 0)
            lo = mid + 1;
        else
            return mid;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 00770050: restore the texture binding saved last (none saved: stage 0, no texture, mode 3).

// @match 00770050 133 ?PopBinding@@ PopBinding
int PopBinding()
{
    vidRENDERER *r = g_vidRenderer;
    int result;
    if (r->binds.count) {
        result = r->vf34(r->binds.Top().stage, r->binds.Top().tex, r->binds.Top().mode);
        r->binds.Pop();
    } else {
        result = r->vf34(0, 0, vidBIND_MODE(3));
    }
    return result;
}
