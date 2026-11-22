#ifndef TYPES_POOLEDOBJBASE_H
#define TYPES_POOLEDOBJBASE_H

// Primary base of PooledObj: vftable slot 0 is the scalar deleting destructor.
struct PooledObjBase {
    virtual ~PooledObjBase();
};

#endif
