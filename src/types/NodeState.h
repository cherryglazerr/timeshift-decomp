#ifndef TYPES_NODESTATE_H
#define TYPES_NODESTATE_H

// State flags reached through NodeStateRef (+0x0c). Placeholder name.
struct NodeState {
    int unk_00[2];                              // +0x00 unknown
    unsigned int bits;                          // +0x08 (0x4002000, 0x80000 changed by Gen_00d1e5d8::vf02)
};

#endif
