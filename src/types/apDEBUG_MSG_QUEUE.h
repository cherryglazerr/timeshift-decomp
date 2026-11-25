#ifndef TYPES_APDEBUG_MSG_QUEUE_H
#define TYPES_APDEBUG_MSG_QUEUE_H

// apDEBUG_MSG_QUEUE (RTTI .?AVapDEBUG_MSG_QUEUE@@, no base classes), vtable 00dbc768.
// Virtual base of apDEBUG_CLIENT. Slot names unknown (mqNN = slot number, kept apart
// from apDEBUG_CLIENT's own vfNN). Members not reconstructed (the destructor 007ec880
// frees +0x1c and destroys a member at +0x04 through 00414560).
class apDEBUG_MSG_QUEUE {
public:
    virtual ~apDEBUG_MSG_QUEUE();               // slot 0: 007ec880 (deleting)
    virtual void mq01(int a);                   // 007ec740
    virtual void mq02();                        // 007ec750
    virtual void mq03();                        // 007ec760
    virtual void mq04();                        // 007ec770
    virtual void mq05();                        // 007ec780
};

#endif
