// Batch 3: Saber functions of 100-300 bytes, callees before callers.
// Class and field names are placeholders until the real ones are known.
#include "vpad.h"

// ---------------------------------------------------------------------------
// Globals

struct Session {
    char pad[0x3c];
    int mode;                                   // +0x3c
    bool IsRemote() const { return mode == 2 || mode == 4; }
};
extern Session *g_session;                      // 00fcab34

struct MsgTarget;

struct Messenger {
    VPAD10(a) VPAD1(b0) VPAD1(b1) VPAD1(b2) VPAD1(b3) VPAD1(b4)
    virtual void Send(MsgTarget *to, int id, void *msg, int arg);   // vtable +0x3c
};
extern Messenger *g_messenger;                  // 00fcab38

// ---------------------------------------------------------------------------
// 004274c0: a child component tells its owner something happened, by message
// 0x43b, unless the session mode handles it directly.

extern unsigned char g_childMsgType;            // 00ec8290

struct ChildMsg {
    unsigned char type;
    unsigned char flags;
    unsigned short size;
    MsgTarget *owner;                           // +0x04
    struct Child *child;                        // +0x08
    int index;                                  // +0x0c
    ChildMsg() : type(g_childMsgType), flags(0x40), child(0), index(-1), size(0x10) {}
};

struct MsgTarget {
    char pad[0x68];
    struct Child **children;                    // +0x68
    int numChildren;                            // +0x6c
    int IndexOf(const Child *c) const
    {
        for (int i = 0; i < numChildren; i++)
            if (children[i] == c)
                return i;
        return 0;
    }
};

struct Child {
    virtual void Direct();                      // vtable +0x00
    MsgTarget *owner;                           // +0x04
    void Notify(int arg);
};

// @near 004274c0 160 ?Notify@Child@@ Child::Notify
void Child::Notify(int arg)
{
    if (g_session->IsRemote()) {
        Direct();
        return;
    }
    ChildMsg msg;
    msg.owner = owner;
    msg.index = owner->IndexOf(this);
    msg.child = this;
    g_messenger->Send(owner, 0x43b, &msg, arg);
}

// ---------------------------------------------------------------------------
// 004215f0: forward an input to the controller's virtual base; in mode 3 a
// state-4 controller also sets a flag and notifies the child component.

struct CtrlBase {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4)
    virtual int GetState();                     // vtable +0x14
    VPAD1(b0) VPAD1(b1) VPAD1(b2)
    virtual void Input(int arg);                // vtable +0x24
};

struct Ctrl : virtual CtrlBase {
    virtual void Own();
};

struct Actor {
    VPAD100(a) VPAD10(b0) VPAD10(b1) VPAD1(c0) VPAD1(c1) VPAD1(c2) VPAD1(c3) VPAD1(c4)
    VPAD1(c5) VPAD1(c6) VPAD1(c7)
    virtual int CanInput();                     // vtable +0x200
    VPAD10(d0) VPAD1(e0) VPAD1(e1) VPAD1(e2) VPAD1(e3) VPAD1(e4) VPAD1(e5) VPAD1(e6)
    virtual Ctrl *GetCtrl();                    // vtable +0x248
    char pad04[0x2e0 - 4];
    Child child;                                // +0x2e0
    char pad2e8[0x2f0 - 0x2e8];
    int triggered;                              // +0x2f0
    void OnInput(int arg);
};

// @near 004215f0 145 ?OnInput@Actor@@ Actor::OnInput
void Actor::OnInput(int arg)
{
    Ctrl *c = GetCtrl();
    if (g_session->mode == 3 && c->GetState() == 4 && arg == 1) {
        triggered = arg;
        child.Notify(0x20000);
    }
    if (g_session->IsRemote()) {
        if (CanInput())
            c->Input(arg);
    }
}
