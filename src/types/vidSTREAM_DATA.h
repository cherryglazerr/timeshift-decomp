#ifndef TYPES_VIDSTREAM_DATA_H
#define TYPES_VIDSTREAM_DATA_H
#include "LeafTexArray.h"

// What vidSTREAM::data points to. Placeholder name; members only as far as used.
struct vidSTREAM_DATA {
    int unk_00[6];                              // +0x00 unknown
    LeafTexArray *texels;                       // +0x18 (tree leaf stream: vidODQ_TREE_LEAF_TEX)
};

#endif
