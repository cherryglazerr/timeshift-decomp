// Batch 5, part A: destructors and reference releases that end in the allocator's
// free (007f5290, pointer in eax). The game's global operator delete forwards to it and
// LTCG inlines operator delete everywhere, so it is modelled here (/GL).
// Names are placeholders. One attempt each.
#include "../types/OwnedArray.h"
#include "../types/HandleEntry.h"
#include "../types/Pair8.h"
#include "../types/OwnedBuffer.h"
#include "../types/EffectNode.h"
#include "../types/PanelNode.h"
#include "../types/VObj4dc.h"
#include "../types/VObj534.h"
#include "../types/VObj4b4.h"
#include "../types/VObj4c4.h"
#include "../types/VObj384.h"
#include "../types/Listener.h"
#include "../types/NameHolder.h"
#include "../types/vidTEXTURE_MGR.h"

void __stdcall DetachEffect(EffectNode *e);     // 00498ff0 (nogl_stubs.cpp)
void __stdcall DetachPanel(PanelNode *p);       // 00504970 (nogl_stubs.cpp)
extern vidTEXTURE_MGR *g_vidTextures;           // 01033a7c, the texture binder (nogl/vid_pass_stubs.cpp)

// ---------------------------------------------------------------------------
// The allocator (ap_dlalloc.cpp in the game). Stand-in body, not compared.

struct FreeBlock;
extern FreeBlock *volatile g_freeList;
void ReleaseBlock(void *p);                     // nogl_stubs.cpp

// Stand-in rules (the game's free, 007f5290, is reached with the pointer in eax and is
// known not to throw): p is used only before any other work, so LTCG passes it in eax
// (a stand-in that kept p across calls got edi); it calls nothing outside the LTCG
// build, so LTCG can prove it does not throw (otherwise callers with EH frames store an
// extra -1 state before freeing); and it is big enough not to be inlined.
void *volatile g_lastFreed;
volatile int g_freeStats[16];

void MemFree(void *p)                           // 007f5290
{
    if (p == 0)
        return;
    g_lastFreed = p;
    for (int i = 0; i < 16; i++) {
        g_freeStats[i] += i;
        if (g_freeStats[i] > 1000)
            g_freeStats[i] -= 1000;
        g_freeStats[(i + 1) & 15] ^= g_freeStats[i];
        g_freeStats[(i + 5) & 15] += g_freeStats[(i + 3) & 15];
        if (g_freeStats[i] == 7)
            g_freeStats[i] = g_freeStats[(i + 9) & 15] * 3;
    }
}

void operator delete(void *p)
{
    MemFree(p);
}

void operator delete[](void *p)
{
    MemFree(p);
}

// ---------------------------------------------------------------------------
// 004024f0 / 00646060 / 006dbfa0: destroy every element, free the block (tail call).

// @match 004024f0 43 ??1?$OwnedArray@UHandleEntry@@@@ OwnedArray<HandleEntry>::~OwnedArray
// @match 00646060 43 ??1?$OwnedArray@UPair8@@@@ OwnedArray<Pair8>::~OwnedArray
// @match 006dbfa0 43 ??1?$OwnedArray@URefHandle@@@@ OwnedArray<RefHandle>::~OwnedArray
template struct OwnedArray<HandleEntry>;
template struct OwnedArray<Pair8>;
template struct OwnedArray<RefHandle>;

// ---------------------------------------------------------------------------
// 004655c0 / 00498f00 / 00504a50: scalar deleting destructors of classes that own a block.

// @match 004655c0 30 ??_GOwnedBuffer@@ OwnedBuffer::`scalar deleting destructor'

// @match 00498f00 40 ??_GEffectNode@@ EffectNode::`scalar deleting destructor'
EffectNode::~EffectNode()
{
    delete buffer;
    DetachEffect(this);
}

// @match 00504a50 40 ??_GPanelNode@@ PanelNode::`scalar deleting destructor'
PanelNode::~PanelNode()
{
    delete buffer;
    DetachPanel(this);
}

// ---------------------------------------------------------------------------
// 004bcd00 / 004bde10 / 004c2580 / 004c5b70 / 004c7d90: scalar deleting destructors of
// classes with the abstract virtual base AbstractObj: the class destructor (this in eax),
// then the virtual base's vftable, then free.

void ShutdownObj(void *o);                      // nogl_stubs.cpp

// @match 004bcd00 40 ??_GVObj4dc@@ VObj4dc::`scalar deleting destructor'
VObj4dc::~VObj4dc() { ShutdownObj(this); }
void VObj4dc::Tick() {}
// @match 004bde10 40 ??_GVObj534@@ VObj534::`scalar deleting destructor'
VObj534::~VObj534() { ShutdownObj(this); }
void VObj534::Tick() {}
// @match 004c2580 40 ??_GVObj4b4@@ VObj4b4::`scalar deleting destructor'
VObj4b4::~VObj4b4() { ShutdownObj(this); }
void VObj4b4::Tick() {}
// @match 004c5b70 40 ??_GVObj4c4@@ VObj4c4::`scalar deleting destructor'
VObj4c4::~VObj4c4() { ShutdownObj(this); }
void VObj4c4::Tick() {}
// @match 004c7d90 40 ??_GVObj384@@ VObj384::`scalar deleting destructor'
VObj384::~VObj384() { ShutdownObj(this); }
void VObj384::Tick() {}

// ---------------------------------------------------------------------------
// 005094e0: drop the user count and the name reference, then the base detach (this in esi).

// @match 005094e0 40 ?Detach@Listener@@ Listener::Detach
void Listener::Detach()
{
    if (counter && g_vidTextures)
        counter->users--;
    name.Release();
    ListenerBase::Detach();
}

// ---------------------------------------------------------------------------
// 006c69b0: assign the shared name.

// @match 006c69b0 40 ?SetName@NameHolder@@ NameHolder::SetName
void NameHolder::SetName(const SharedRef &n)
{
    name = n;
}

// ---- definitions the link needs (not part of the comparison) ----
FreeBlock *volatile g_freeList;

OwnedArray<HandleEntry> *volatile g_5bArrA;
OwnedArray<Pair8> *volatile g_5bArrB;
OwnedArray<RefHandle> *volatile g_5bArrC;
OwnedBuffer *volatile g_5bBuf;
EffectNode *volatile g_5bEffect;
PanelNode *volatile g_5bPanel;
AbstractObj *volatile g_5bObj;
volatile int g_5bKind;

typedef void (Listener::*FnDetach)();
typedef void (NameHolder::*FnSetName)(const SharedRef &);
volatile FnDetach g_5bDetach = &Listener::Detach;
volatile FnSetName g_5bSetName = &NameHolder::SetName;
Listener *volatile g_5bListener;
NameHolder *volatile g_5bHolder;
SharedRef *volatile g_5bName;

static void Batch5bUse()
{
    delete g_5bArrA;
    delete g_5bArrB;
    delete g_5bArrC;
    delete g_5bBuf;
    delete g_5bEffect;
    delete g_5bPanel;
    switch (g_5bKind) {
    case 0: g_5bObj = new VObj4dc; break;
    case 1: g_5bObj = new VObj534; break;
    case 2: g_5bObj = new VObj4b4; break;
    case 3: g_5bObj = new VObj4c4; break;
    case 4: g_5bObj = new VObj384; break;
    }
    delete g_5bObj;
}

typedef void (*FnUse5b)();
volatile FnUse5b g_5bUse = &Batch5bUse;

void LTCG_ROOTS_batch5b()
{
    g_5bUse();
    (g_5bListener->*g_5bDetach)();
    (g_5bHolder->*g_5bSetName)(*g_5bName);
}
