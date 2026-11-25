#ifndef TYPES_IDNODE_H
#define TYPES_IDNODE_H

// A node of IdSet: in a bucket chain it holds a key; on the free list (IdNodeList)
// the same word is the back link.
struct IdNode {
    IdNode *next;                               // +0x00
    union {
        int key;                                // +0x04: in a bucket
        IdNode *prev;                           // +0x04: on the free list
    };
};

#endif
