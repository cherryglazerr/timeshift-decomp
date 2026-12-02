#ifndef TYPES_LEAFTEXQUAD_H
#define TYPES_LEAFTEXQUAD_H

// Texture coordinates of the four corners of one leaf (32 bytes): the buffer at 01036400
// that vidODQ_TREE_LEAF_TEX::vf01 fills and returns.
struct LeafTexQuad {
    float uv[8];                                // (u, v) per corner
};

#endif
