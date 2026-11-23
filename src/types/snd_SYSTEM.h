#ifndef TYPES_SND_SYSTEM_H
#define TYPES_SND_SYSTEM_H

namespace snd {

// snd::SYSTEM (RTTI .?AVSYSTEM@snd@@), vtable 00db772c; the game's instance pointer is at
// 0107f8b8. Only the members Saber code reached so far are declared.
class SYSTEM {
public:
    virtual ~SYSTEM();
    unsigned flags;                             // +0x04: bit 0 = check the calling thread
};

}

#endif
