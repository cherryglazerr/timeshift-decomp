#ifndef TYPES_SND_ITERATOR_IMPL_H
#define TYPES_SND_ITERATOR_IMPL_H
#include "SndInfoEntry.h"
#include "SndInfo.h"
#include "SndPlaying.h"

namespace snd {

// snd::ITERATOR_IMPL (RTTI .?AVITERATOR_IMPL@snd@@, no base classes), vtable 00db7798.
// Slots 0-5 are pure; the virtual destructor is the last slot (deleting: 00787aa0).
// Slot 2 is GetInfo (__FUNCTION__ string in snd::INFO_ITERATOR_IMPL::GetInfo, 0078c610);
// the other names are unknown.
class ITERATOR_IMPL {
public:
    virtual void vf00() = 0;                    // slot 0: advance
    virtual bool vf01() = 0;                    // slot 1: true at the end
    virtual bool GetInfo(SndInfo *info) = 0;            // slot 2
    virtual SndInfoEntry *vf03() = 0;           // slot 3
    virtual ITERATOR_IMPL *vf04() = 0;          // slot 4: clone
    virtual SndPlaying *vf05() = 0;             // slot 5
    virtual ~ITERATOR_IMPL() {}                 // slot 6
};

}

#endif
