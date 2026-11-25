#ifndef TYPES_RENDOBJ_SPLIT_H
#define TYPES_RENDOBJ_SPLIT_H

// rendOBJ_SPLIT (RTTI .?AVrendOBJ_SPLIT@@, no base classes), vtable 00db7cc0. Slots 1-3
// are pure. Slot 4 (0079d6b0) frees the object as an array element. Names unknown.
class rendOBJ_SPLIT {
public:
    virtual ~rendOBJ_SPLIT() {}                 // slot 0: 0079d6d0 (deleting)
    virtual int vf01(int a, int b) = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04();                        // 0079d6b0
};

#endif
