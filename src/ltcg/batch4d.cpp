// Batch 4, whole-program functions (/GL, /LTCG). Names are placeholders.
#include <string.h>

// ---------------------------------------------------------------------------
// 007a0a10: record that packet `bit` of sequence `seq` arrived (this in eax, seq in
// ecx, bit on the stack). A newer sequence (or a later bit of the same sequence)
// moves the window: the bits skipped over are cleared.

struct AckWindow {
    char pad[0x1ad];
    unsigned char lastBit;                      // +0x1ad
    char pad1ae[2];
    int isNew;                                  // +0x1b0
    unsigned short lastSeq;                     // +0x1b4
    char pad1b6[2];
    unsigned int bits[8];                       // +0x1b8
    void SetBit(int b) { bits[b >> 5] |= 1 << (b & 31); }
    void ClearBit(int b) { bits[b >> 5] &= ~(1 << (b & 31)); }
    void Receive(unsigned short seq, unsigned char bit);
};

inline bool SeqNewer(unsigned short a, unsigned short b) { return (short)(a - b) > 0; }

// Near (2 runs): the body matches, but in our link LTCG hands `bit` over in bl
// (163 bytes) where the game pushes it (push ebx / mov bl,[esp+8], 171 bytes).
// Busy registers at the harness call site did not change that; the one real
// caller (0079f390) is 876 bytes. Same as 00631dd0 in batch4c.cpp.
// @near 007a0a10 171 ?Receive@AckWindow@@ AckWindow::Receive
void AckWindow::Receive(unsigned short seq, unsigned char bit)
{
    if (SeqNewer(seq, lastSeq) || (seq == lastSeq && (signed char)(bit - lastBit) > 0)) {
        lastBit++;
        isNew = 1;
        lastSeq = seq;
        while (lastBit != bit)
            ClearBit(lastBit++);
    } else {
        isNew = 0;
    }
    SetBit(bit);
}

// ---------------------------------------------------------------------------
// 007ba520: a challenge reply from the master server (this in edi): the sender must
// be g_masterAddr and the packet must start FE FD 09; the challenge follows big
// endian. Returns 0 when it was read.

struct NetAddress {
    short family;                               // +0x00
    unsigned short port;                        // +0x02
    unsigned char ip[4];                        // +0x04
    char zero[8];                               // +0x08 (a sockaddr_in)
    int ReadChallenge(const char *pkt, unsigned int *challenge) const;
};
extern NetAddress g_masterAddr;                 // 010808b4

static const unsigned char kChallengeHeader[3] = { 0xfe, 0xfd, 0x09 };

// Near (3 runs): body as in the game, but LTCG hands pkt over in ebx in our link
// (260 bytes) where the game pushes it (266), as with 007a0a10 and 00631dd0. Also
// modelled with its real caller 007ba630 below; no change.
// @near 007ba520 266 ?ReadChallenge@NetAddress@@ NetAddress::ReadChallenge
int NetAddress::ReadChallenge(const char *pkt, unsigned int *challenge) const
{
    if (memcmp(ip, g_masterAddr.ip, 4) == 0 && port == g_masterAddr.port &&
        memcmp(pkt, kChallengeHeader, 3) == 0) {
        *challenge = ((((pkt[3] << 8) | (unsigned char)pkt[4]) << 8 | (unsigned char)pkt[5]) << 8)
                     | (unsigned char)pkt[6];
        return 0;
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 007b2b70 / 007ba630: poll the master server socket for its challenge reply.

struct sockaddr;
struct fd_set { unsigned int fd_count; unsigned int fd_array[64]; };
struct timeval { long tv_sec, tv_usec; };
// ws2_32, called through jump thunks
extern "C" int __stdcall recvfrom(int s, char *buf, int len, int flags, sockaddr *from, int *fromlen);
extern "C" int __stdcall closesocket(int s);
extern "C" int __stdcall select(int n, fd_set *r, fd_set *w, fd_set *e, const timeval *t);
extern "C" int __stdcall __WSAFDIsSet(unsigned int s, fd_set *set);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

void ResendMasterQuery();                       // 007ba390 (nogl_stubs.cpp)

extern int g_masterSocket;                      // 010808b0
extern unsigned long g_masterSendTime;          // 01080908
extern int g_masterTries;                       // 0108090c
extern int g_masterState;                       // 0109630c

// 007b2b70: is there data to read on the socket (socket in edi)?
// Near (2 runs): with one caller LTCG folds the global socket into it; with stand-in
// callers for the other eight it takes s on the stack and keeps `readable` in edi
// (113 vs 106 bytes, sub esp,114h vs 10Ch).
// @near 007b2b70 106 ?SocketReadable@@ SocketReadable
int SocketReadable(int s)
{
    timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    fd_set fds;
    fds.fd_count = 1;
    fds.fd_array[0] = s;
    int r = select(64, &fds, 0, 0, &tv);
    if (r == -1)
        return 0;
    int readable = 0;
    if (r > 0 && __WSAFDIsSet(s, &fds))
        readable = 1;
    if (r != 1)
        return 0;
    return readable;
}

// 007ba630: 0 while waiting, 1 when the master gave up or never answered,
// otherwise 2 | 1 per the reply flags.
// Near (2 runs): frame 64h vs 68h and 316 vs 288 bytes; depends on the two
// conventions above. It has a /GS cookie (char buf[64]), so a match would prove /GS.
// @near 007ba630 288 ?PollMasterReply@@ PollMasterReply
int PollMasterReply()
{
    int fromLen = 16;
    if (g_masterSocket == -1) {
        g_masterState = 1;
        return 1;
    }
    if (SocketReadable(g_masterSocket)) {
        NetAddress from;
        char buf[64];
        if (recvfrom(g_masterSocket, buf, 64, 0, (sockaddr *)&from, &fromLen) >= 7) {
            unsigned int reply;
            if (from.ReadChallenge(buf, &reply) == 0) {
                closesocket(g_masterSocket);
                char flags = (char)reply;
                if (flags & 1) {
                    g_masterState = 2;
                    return 2;
                }
                g_masterState = (flags & 2) | 1;
                return g_masterState;
            }
        }
    }
    if (GetTickCount() > g_masterSendTime + 2000) {
        if (g_masterTries == 1) {
            closesocket(g_masterSocket);
            g_masterState = 1;
            return 1;
        }
        ResendMasterQuery();
        g_masterTries++;
    }
    return 0;
}

// ---- definitions the link needs (not part of the comparison) ----
struct Batch4dRoots {
    AckWindow win;
    int socks[4];
    unsigned short seq;
    unsigned char bit;
    void Go();
};

void Batch4dRoots::Go()
{
    win.Receive(seq, bit);
    win.isNew = PollMasterReply();
    // the game polls other sockets through SocketReadable from eight more places
    for (int i = 0; i < 4; i++)
        if (SocketReadable(socks[i]))
            socks[i] = -1;
}

NetAddress g_masterAddr;
NetAddress *volatile g_masterAddrRef = &g_masterAddr;
int g_masterSocket;
unsigned long g_masterSendTime;
int g_masterTries;
int g_masterState;

typedef void (Batch4dRoots::*FnBatch4d)();
volatile FnBatch4d g_rootBatch4d = &Batch4dRoots::Go;
Batch4dRoots *volatile g_rootBatch4dObj;

void LTCG_ROOTS_batch4d()
{
    (g_rootBatch4dObj->*g_rootBatch4d)();
}
