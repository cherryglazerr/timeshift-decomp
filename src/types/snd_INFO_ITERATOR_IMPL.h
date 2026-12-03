#ifndef TYPES_SND_INFO_ITERATOR_IMPL_H
#define TYPES_SND_INFO_ITERATOR_IMPL_H
#include "snd_ITERATOR_IMPL.h"
#include "SndInfoList.h"

namespace snd {

// snd::INFO_ITERATOR_IMPL (RTTI, base snd::ITERATOR_IMPL), vtable 00db7878, 12 bytes.
// Implicit destructor (the deleting destructor 00787ed0 stores the base vtable).
class INFO_ITERATOR_IMPL : public ITERATOR_IMPL {
public:
    virtual void vf00();                        // 00787de0
    virtual bool vf01();                        // 00787e00
    virtual bool GetInfo(SndInfo *info);              // 0078c610
    virtual SndInfoEntry *vf03();               // 00787e20
    virtual ITERATOR_IMPL *vf04();              // 00787e50
    virtual SndPlaying *vf05();                 // 00787e40

    int index;                                  // +0x04
    SndInfoList *list;                          // +0x08
};

}

#endif
