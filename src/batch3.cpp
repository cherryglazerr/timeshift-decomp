// Batch 3: Saber functions of 100-300 bytes, callees before callers.
// Class and field names are placeholders until the real ones are known.
#include "types/Session.h"
#include "types/Messenger.h"
#include "types/ChildMsg.h"
#include "types/Child.h"
#include "types/Actor.h"

// ---------------------------------------------------------------------------
// Globals

extern Session *g_session;                      // 00fcab34

extern Messenger *g_messenger;                  // 00fcab38

// ---------------------------------------------------------------------------
// 004274c0: a child component tells its owner something happened, by message
// 0x43b, unless the session mode handles it directly.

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
