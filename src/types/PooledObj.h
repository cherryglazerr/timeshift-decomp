#ifndef TYPES_POOLEDOBJ_H
#define TYPES_POOLEDOBJ_H
#include "PooledObjBase.h"
#include "RefCounted.h"
#include "ChildList.h"

// An object in the global pool g_pool (01098590, 1800 RefPtrs), released by 00682a20.
// RefCounted is the base at +4.
struct PooledObj : PooledObjBase, RefCounted {
    unsigned short unk_08_0 : 1;                // +0x08
    unsigned short dying : 1;
    unsigned char unk_0a[2];
    int unk_0c[4];
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c[172];
    ChildList attached;                         // +0x2dc
    ChildList linked;                           // +0x2f0
    bool IsDying() const { return dying; }
};

#endif
