// Batch 5, part B: whole-program functions of 300-600 bytes (/GL, /LTCG).
// Names are placeholders.
#include "../types/DeviceCaps.h"
#include "../types/MsgQueue.h"
#include "../types/PoseState.h"
#include "../types/RateTable.h"
#include "../win32_api.h"

#pragma comment(lib, "C:/timeshift-work/libs/sdk/winmm.lib")

// ---------------------------------------------------------------------------
// 007aca20: translate a 64-bit caps word into the device's capability bits
// (this in edx, callee pops the caps).

// @match 007aca20 590 ?SetFromCaps@DeviceCaps@@ DeviceCaps::SetFromCaps
void DeviceCaps::SetFromCaps(unsigned __int64 caps)
{
    if (caps & 0x80000) flags |= 0x1;
    if (caps & 0x100000) flags |= 0x2;
    if (caps & 0x200000) flags |= 0x4;
    if (caps & 0x400000) flags |= 0x8;
    if (caps & 0x800000) flags |= 0x10;
    if (caps & 0x2) flags |= 0x20;
    if (caps & 0x8) flags |= 0x40;
    if (caps & 0x10) flags |= 0x80;
    if (caps & 0x20) flags |= 0x100;
    if (caps & 0x8000) flags |= 0x200;
    if (caps & 0x10000) flags |= 0x400;
    if (caps & 0x20000) flags |= 0x800;
    if (caps & 0x40000) flags |= 0x1000;
    if (caps & 0x80) flags |= 0x2000;
    if (caps & 0x100) flags |= 0x4000;
    if (caps & 0x200) flags |= 0x8000;
    if (caps & 0x400) flags |= 0x10000;
    if (caps & 0x800) flags |= 0x20000;
    if (caps & 0x1000000) flags |= 0x40000;
    if (caps & 0x2000000) flags |= 0x80000;
    if (caps & 0x8000000) flags |= 0x100000;
    if (caps & 0x10000000) flags |= 0x200000;
    if (caps & 0x20000000) flags |= 0x400000;
    if (caps & 0x40000000) flags |= 0x800000;
    if (caps & 0x80000000) flags |= 0x1000000;
    if (caps & 0x200000000) flags |= 0x2000000;
    if (caps & 0x400000000) flags |= 0x4000000;
    if (caps & 0x800000000) flags |= 0x8000000;
    if (caps & 0x1000000000) flags |= 0x10000000;
    if (caps & 0x2000000000) flags |= 0x20000000;
}

// ---------------------------------------------------------------------------
// 007a0da0: index of the first entry equal to key in the sorted queue, else the
// insertion point (this in eax). Sequence numbers compare with wrap-around.

inline int SeqLess(const QueuedMsg &a, const QueuedMsg &b)
{
    short d = a.seq - b.seq;
    if (d < 0)
        return 1;
    if (d == 0 && (a.flags & 1) && !(b.flags & 1))
        return 1;
    return 0;
}

inline int CompareSeq(const QueuedMsg &a, const QueuedMsg &b)
{
    if (SeqLess(a, b))
        return -1;
    return SeqLess(b, a) != 0;
}

// Near (3 real runs + 1 on a stale build): 301 bytes, identical up to the epilogue of
// the not-found return, where the game moves lo into eax after pop edi / pop esi and
// our build before them. The int SeqLess with `!= 0` gives the game's mov ecx,1 /
// setne pair; distinct key objects in the harness keep LTCG from folding the key in.
// @near 007a0da0 301 ?Find@MsgQueue@@ MsgQueue::Find
int MsgQueue::Find(const QueuedMsg &key) const
{
    int lo = 0;
    int hi = count;
    while (lo != hi) {
        int mid = (lo + hi) >> 1;
        int c = CompareSeq(data[mid], key);
        if (c > 0)
            hi = mid;
        else if (c < 0)
            lo = mid + 1;
        else {
            while (mid > 0 && CompareSeq(data[mid - 1], key) == 0)
                mid--;
            return mid;
        }
    }
    return lo;
}

// ---------------------------------------------------------------------------
// 007cd570: PoseState's compiler-generated assignment (this in eax, source in ecx).
// The code is what the class definition generates.
// Near (2 runs): our LTCG inlines the generated operator= into every harness caller
// (also with seven call sites), so there is no out-of-line copy to compare.
// @near 007cd570 466 ??4PoseState@@ PoseState::operator=

// ---------------------------------------------------------------------------
// 0077e890: update connection i's send rate from its latest link statistics
// (index in eax, this in ecx).

// Near (1 attempt): same blocks and order, but every min/max clamp in the game is a
// short branch (cmp / jle / mov) where our build emits cmov. cl emits cmov only with
// /arch:SSE, so this module of the game was built without /arch:SSE (checked with a
// scratch compile of the clamp). Also: the game writes two compares the other way
// round (bandwidth * 100 >= savedRate * 110, ping < 50) and has a 0x14 frame (ours 0xc).
// @near 0077e890 546 ?Update@RateTable@@ RateTable::Update
void RateTable::Update(int i)
{
    RateControl &r = slots[i];
    unsigned long now = timeGetTime();
    NetStats *s = r.stats;
    int updated = s->updated;
    int ping = s->ping;
    int loss = s->loss;
    int jitter = s->jitter;
    int bandwidth = s->bandwidth;
    s->updated = 0;
    if (!updated)
        return;
    if (r.state == 1) {
        r.startPing = ping;
        r.startBandwidth = bandwidth;
        r.startJitter = jitter;
        r.startLoss = loss;
        r.peak = 0;
        r.state = 4;
        r.stateTime = now;
        r.bestPing = ping;
    } else if (r.state == 2 || r.state == 4) {
        if (ping > 50 && (ping * 100 > r.bestPing * 130 || loss >= 2) && r.rate > bandwidth) {
            int saved = r.minRate;
            if (saved < bandwidth)
                saved = bandwidth;
            r.savedRate = saved;
            r.savedPing = ping;
            r.peak = bandwidth;
            r.wasLow = bandwidth * 100 < r.rate * 70;
            r.tries = 0;
            int rate;
            if (r.bestPing * 150 < ping * 100 || loss > 5)
                rate = bandwidth / 2;
            else
                rate = bandwidth * 8 / 10;
            if (rate <= r.minRate)
                rate = r.minRate;
            r.rate = rate;
            r.state = 3;
        } else if (r.state == 4 && r.peak < bandwidth) {
            r.peak = bandwidth;
            int rate = bandwidth * 115 / 100;
            if (rate > r.maxRate)
                rate = r.maxRate;
            if (rate < r.minRate)
                rate = r.minRate;
            r.rate = rate;
            if (rate >= r.maxRate) {
                r.state = 2;
                r.stateTime = now;
            }
        }
        if (ping < r.bestPing)
            r.bestPing = ping;
    } else if (r.state == 3 && r.savedRate * 110 > bandwidth * 100 &&
               (r.tries++ >= 5 || ping <= 49 || r.savedPing * 110 > ping * 100)) {
        int rate = r.minRate;
        if (rate < r.savedRate)
            rate = r.savedRate;
        r.rate = rate;
        r.stateTime = now;
        r.state = r.wasLow ? 4 : 2;
        r.bestPing = ping;
    }
    int rate = r.rate;
    if (rate > r.maxRate)
        rate = r.maxRate;
    if (rate < r.minRate)
        rate = r.minRate;
    r.rate = rate;
    int peak = rate * 100 / 115;
    if (peak <= r.peak)
        peak = r.peak;
    r.peak = peak;
}

// ---- definitions the link needs (not part of the comparison) ----
DeviceCaps *volatile g_5dCaps;
MsgQueue *volatile g_5dQueue;
QueuedMsg *volatile g_5dKey[4];
PoseState *volatile g_5dPose[8];
RateTable *volatile g_5dRates;
volatile unsigned __int64 g_5dCapsWord;
volatile int g_5dInt;

static void Batch5dUseA()
{
    g_5dCaps->SetFromCaps(g_5dCapsWord);
    g_5dInt = g_5dQueue->Find(*g_5dKey[g_5dInt & 3]);
    *g_5dPose[0] = *g_5dPose[1];
    *g_5dPose[2] = *g_5dPose[3];
    g_5dRates->Update(g_5dInt);
}

static void Batch5dUseB()
{
    g_5dCaps->SetFromCaps(g_5dCapsWord + 1);
    if (g_5dQueue->Find(*g_5dKey[1]) > 0)
        *g_5dPose[1] = *g_5dPose[0];
    *g_5dPose[4] = *g_5dPose[5];
    *g_5dPose[6] = *g_5dPose[7];
    *g_5dPose[g_5dInt & 7] = *g_5dPose[3];
    for (int i = 0; i < 4; i++)
        g_5dRates->Update(i);
}

typedef void (*FnUse5d)();
volatile FnUse5d g_5dUse[2] = { &Batch5dUseA, &Batch5dUseB };

void LTCG_ROOTS_batch5d()
{
    g_5dUse[0]();
    g_5dUse[1]();
}
