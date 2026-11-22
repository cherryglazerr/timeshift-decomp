#ifndef TYPES_EFFECTNODE_H
#define TYPES_EFFECTNODE_H

// 00498f00
struct EffectNode {
    int unk_00[220];
    int *buffer;                                // +0x370
    ~EffectNode();
};

#endif
