// Batch 11: medium methods of classes that already have headers (plain build).
#include <string.h>
#include <stdlib.h>
#include "types/InputDevice.h"
#include "types/DIPROPDWORD.h"
#include "types/DIDATAFORMAT.h"
#include "types/XINPUT_CAPABILITIES.h"
#include "win32_api.h"
#include "types/Range.h"
#include "types/IdSet.h"
#include "types/AdjGraph.h"

// ---------------------------------------------------------------------------
// _inpINPUT (vtable 00db7034), modelled by InputDevice. DirectInput cooperative
// level flags: 1 exclusive, 2 non-exclusive, 4 foreground, 8 background, 0x10 no
// Windows key.

// @match 00786650 173 ?vf03@InputDevice@@ _inpINPUT::vf03
void InputDevice::vf03(int acquire)
{
    if (acquire) {
        if (keyboard)
            keyboard->Acquire();
        if (mouse)
            mouse->Acquire();
        if (joystick)
            joystick->Acquire();
    } else {
        if (keyboard)
            keyboard->Unacquire();
        if (mouse)
            mouse->Unacquire();
        if (joystick)
            joystick->Unacquire();
    }
    memset(state, 0, sizeof(state));
}

// @match 00786590 191 ?vf04@InputDevice@@ _inpINPUT::vf04
// One shared failure exit (the game places it after the last check).
int InputDevice::vf04(int window, int exclusive)
{
    HWND w = (HWND)window;
    vf03(0);
    if (keyboard && keyboard->SetCooperativeLevel(w, 0x16))
        goto fail;
    if (exclusive) {
        if (mouse && mouse->SetCooperativeLevel(w, 5))
            goto fail;
        if (joystick && joystick->SetCooperativeLevel(w, 5))
            goto fail;
    } else {
        if (mouse && mouse->SetCooperativeLevel(w, 6))
            goto fail;
        if (joystick && joystick->SetCooperativeLevel(w, 6))
            goto fail;
    }
    if (joystick && joystick->SetCooperativeLevel(w, 9))
        goto fail;
    vf03(1);
    this->window = w;
    return 1;
fail:
    return 0;
}

static inline float Clamp01(float v)
{
    if (v < 0.0f)
        return 0.0f;
    if (v > 1.0f)
        return 1.0f;
    return v;
}

// @match 007bd400 210 ?vf07@InputDevice@@ _inpINPUT::vf07
void InputDevice::vf07(float a, int)
{
    unk_1b74 = Clamp01(a) * 2.0f - 1.0f;
    unk_1b78 = Clamp01(a) * 2.0f - 1.0f;
    unk_1b7c = 0.0f;
    for (int i = 0; i < 6; i++) {
        unk_4c0[i] = 0.0f;
        unk_b64[i] = 0.0f;
    }
}

extern int g_escapeDown;                        // 01081914

// @match 007bc140 270 ?vf24@InputDevice@@ _inpINPUT::vf24
void InputDevice::vf24()
{
    if (keyboard == 0)
        return;
    do {
        long hr = keyboard->GetDeviceState(sizeof(keyState), keyState);
        if (hr != (long)0x8007001e) {           // DIERR_INPUTLOST
            if (hr >= 0) {
                for (int i = 0; i <= 0xff; i++) {
                    if (keyState[i] & 0x80)
                        keys[i] = 1.0f;
                    else
                        keys[i] = 0.0f;
                }
                g_escapeDown = keys[DIK_ESCAPE] > 1e-5f;
            }
            break;
        }
    } while (keyboard->Acquire() >= 0);
    if (caps & 0x20) {
        DWORD n = 30;
        if (keyboard->GetDeviceData(sizeof(DIDEVICEOBJECTDATA), events, &n, 0) >= 0) {
            for (int i = 0; i < (int)n; i++)
                if (events[i].dwData & 0x80)
                    keys[events[i].dwOfs] = 1.0f;
        }
    }
}

// dinput8.lib data and dinput.h property ids.
extern "C" const GUID GUID_SysMouse;            // 00d6a490
extern "C" const DIDATAFORMAT c_dfDIMouse;      // 00d6bafc
#define DIPROP_BUFFERSIZE ((const GUID *)1)

// @match 007bcf70 153 ?vf27@InputDevice@@ _inpINPUT::vf27
int InputDevice::vf27()
{
    DIPROPDWORD prop;
    prop.diph.dwSize = sizeof(DIPROPDWORD);
    prop.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    prop.diph.dwObj = 0;
    prop.diph.dwHow = 0;
    prop.dwData = 30;
    if (dinput->CreateDevice(GUID_SysMouse, &mouse, 0) != 0)
        goto fail;
    if (mouse->SetDataFormat(&c_dfDIMouse) != 0)
        goto fail;
    if (mouse->SetProperty(DIPROP_BUFFERSIZE, &prop.diph) != 0)
        goto fail;
    return 1;
fail:
    if (mouse)
        mouse->Release();
    mouse = 0;
    return 0;
}

typedef DWORD (__stdcall *XInputGetCapabilitiesFn)(DWORD user, DWORD flags, XINPUT_CAPABILITIES *caps);

// @match 007bc630 157 ?vf33@InputDevice@@ _inpINPUT::vf33
int InputDevice::vf33()
{
    if (joystick == 0)
        return 0;
    hasGamepad = 0;
    xinput = LoadLibraryW(L"xinput9_1_0.dll");
    if (xinput == 0)
        return 0;
    XInputGetCapabilitiesFn getCaps =
        (XInputGetCapabilitiesFn)GetProcAddress(xinput, "XInputGetCapabilities");
    xinputSetState = GetProcAddress(xinput, "XInputSetState");
    XINPUT_CAPABILITIES caps = {};
    getCaps(0, 1, &caps);
    if (caps.Type == 1 && caps.SubType == 1)
        hasGamepad = 1;
    return 1;
}


// ---------------------------------------------------------------------------
// Range

extern "C" void FreeResourceHandle(void *p);    // 007e4700 (cdecl; batch2.cpp passes an int)

// @match 009350e0 170 ?Clear@Range@@ Range::Clear
bool Range::Clear()
{
    if (IsKeep() && IsBit3() && !IsBit4()) {
        for (int i = 0; i < count; i++) {
            start = entries[i].pos + 2;
            if (unk_18 == 0)
                vf06(start);
            int v = entries[i].value;
            Write(&v, 4, 4);
        }
    }
    vf04(0);
    flags = 0;
    end = 0;
    start = 0;
    count = 0;
    unk_10 = 0;
    if (entries != 0)
        FreeResourceHandle(entries);
    entries = 0;
    return !IsBit6();
}

// ---------------------------------------------------------------------------
// IdSet

// @match 009491b0 153 ?Remove@IdSet@@ IdSet::Remove
int IdSet::Remove(const int &id)
{
    if (numBuckets == 0)
        return 0;
    int removed = 0;
    IdNode **slot = &buckets[abs(id) % numBuckets];
    for (;;) {
        IdNode *n = *slot;
        while (n != 0 && n->key != id) {
            n = n->next;
            slot = &(*slot)->next;
        }
        if (n == 0)
            return removed;
        n = Unlink(slot);
        if (n == 0)
            return removed;
        removed++;
        freeNodes.Append(n);
    }
}

// ---------------------------------------------------------------------------
// AdjGraph

// @match 009ae230 310 ?GatherNode@AdjGraph@@ AdjGraph::GatherNode
// Add the unused items of one node of a group to the current output entry (the entry
// itself was started by the caller; compare Gather 009ae070).
void AdjGraph::GatherNode(int group, unsigned int node, GatherOut *out)
{
    int n = GroupSize(group);
    if (n == 0)
        return;
    const unsigned short *nodes = &groupNodes[GroupBegin(group)];
    int k;
    for (k = 0; k < n; k++)
        if (node == nodes[k])
            break;
    if (k >= n)
        return;
    int idx = GroupBegin(group) + k;
    int first = runStart[idx];
    int count = runStart[idx + 1] - first;
    int offset = itemBase[node];
    for (int m = 0; m < count; m++) {
        unsigned short item = runItems[first + m];
        int bit = offset + item;
        if (!(usedBits[bit >> 5] & (1 << (bit & 31)))) {
            if (out->total >= out->maxItems)
                return;
            out->itemCounts[out->count]++;
            out->items[out->total] = item;
            out->total++;
            usedBits[bit >> 5] |= 1 << (bit & 31);
        }
    }
}
