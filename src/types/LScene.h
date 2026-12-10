#ifndef TYPES_LSCENE_H
#define TYPES_LSCENE_H

struct L;

// What L::scene (+0xbc) points to: a table of all nodes at +0x1c8, indexed by the short node
// indices of a buffer set (00970d00). Name unknown.
struct LScene {
    int unk_00[112];                            // +0x00
    L *root;                                    // +0x1c0 (cleared when the root detaches, 00960040)
    int count;                                  // +0x1c4 (entries of nodes)
    L **nodes;                                  // +0x1c8
};

#endif
