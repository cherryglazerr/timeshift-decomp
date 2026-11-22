#ifndef TYPES_ANIM_H
#define TYPES_ANIM_H
#include "Object.h"


struct Anim : virtual Object {
    virtual void AnimV0();
    virtual void Start();                       // +0x04
    virtual void Stop();                        // +0x08
};

#endif
