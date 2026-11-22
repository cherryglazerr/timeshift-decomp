#ifndef TYPES_ABSTRACTOBJ_H
#define TYPES_ABSTRACTOBJ_H

// Abstract virtual base of the five classes below; its vftable (00d83770) is all
// _purecall but for the destructor.
struct AbstractObj {
    virtual ~AbstractObj() {}
    virtual void Tick() = 0;
};

#endif
