#ifndef TYPES_NOTIFIER_H
#define TYPES_NOTIFIER_H

// The object at g_notifier (0109606c).
struct Notifier {
    virtual void Unk0();
    virtual void Unk4();
    virtual void Notify();                      // vtable +8
};

#endif
