#ifndef TYPES_SMALLNODECURSOR_H
#define TYPES_SMALLNODECURSOR_H
#include "ApArray.h"
#include "SmallNodeList.h"

// The global table of SmallNodeList buckets (data 00ecb7fc, count 00ecb800). Placeholder name.
extern ApArray<SmallNodeList> g_smallBuckets;

// PLACEHOLDER: a position in g_smallBuckets (bucket index, node), walked from each bucket's
// last node towards its first and on to the next bucket; {-1, 0} past the end. Returned by
// value through a hidden pointer, so it has a constructor.
struct SmallNodeCursor {
    int bucket;                                 // +0x00
    SmallNode *node;                            // +0x04
    SmallNodeCursor(int b, SmallNode *n) : bucket(b), node(n) {}
    SmallNodeCursor Next();                     // 00947e90 (placeholder name)
};

#endif
