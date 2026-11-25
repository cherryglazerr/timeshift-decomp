#ifndef TYPES_VIDOBJ_SPLIT_H
#define TYPES_VIDOBJ_SPLIT_H
#include "rendOBJ_SPLIT.h"

// vidOBJ_SPLIT (RTTI, base rendOBJ_SPLIT), vtable 00db7cec, 0xc0 bytes (allocated with
// new[]: slot 0 is the vector deleting destructor 0079dd20, which runs the out-of-line
// destructor 0079db10 with this in esi). Names unknown.
class vidOBJ_SPLIT : public rendOBJ_SPLIT {
public:
    virtual ~vidOBJ_SPLIT();                    // 0079db10
    virtual int vf01(int a, int b);             // 0079d760
    virtual void vf02();                        // 0079d770
    virtual void vf03();                        // 0079db60
    virtual void vf04();                        // 0079d780

    int unk_04[47];
};

#endif
