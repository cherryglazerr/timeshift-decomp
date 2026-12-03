#ifndef TYPES_SND_PLAYING_ITERATOR_IMPL_H
#define TYPES_SND_PLAYING_ITERATOR_IMPL_H
#include "snd_ITERATOR_IMPL.h"
#include "SndPlayingNode.h"

namespace snd {

// snd::PLAYING_ITERATOR_IMPL (RTTI, base snd::ITERATOR_IMPL), vtable 00db7898, 8 bytes.
// Implicit destructor (the deleting destructor 00787fa0 stores the base vtable).
class PLAYING_ITERATOR_IMPL : public ITERATOR_IMPL {
public:
    virtual void vf00();                        // 00787ef0
    virtual bool vf01();                        // 00787f00
    virtual bool GetInfo(SndInfo *info);              // 00787f10
    virtual SndInfoEntry *vf03();               // 00787f20
    virtual ITERATOR_IMPL *vf04();              // 00787f40
    virtual SndPlaying *vf05();                 // 00787f30

    SndPlayingNode *node;                       // +0x04
};

}

#endif
