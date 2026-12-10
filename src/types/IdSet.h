#ifndef TYPES_IDSET_H
#define TYPES_IDSET_H
#include "IdNode.h"
#include "IdNodeList.h"

// A hash set of ints (ItemRegistry +0x10): chains of IdNode per bucket, removed nodes
// go to a free list.
struct IdSet {
    int count;                                  // +0x00
    IdNode **buckets;                           // +0x04
    int numBuckets;                             // +0x08
    int unk_0c[5];                              // +0x0c
    IdNodeList freeNodes;                       // +0x20
    int Remove(const int &id);                  // 009491b0: removes every node with key id
    void Clear();                               // 00949250: every node to the free list
    // Unlink the node *slot points at (0 when there is none).
    IdNode *Unlink(IdNode **slot)
    {
        IdNode *n = *slot;
        if (n == 0)
            return 0;
        count--;
        *slot = n->next;
        return n;
    }
};

#endif
