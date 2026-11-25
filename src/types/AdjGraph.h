#ifndef TYPES_ADJGRAPH_H
#define TYPES_ADJGRAPH_H
#include "../vpad.h"
#include "GatherOut.h"

// 009ae070 / 009ae230: groups of nodes, each node with a run of items; a bit set
// marks items already handed out. groupStart entries carry a flag in bit 31.
struct AdjGraph {
    VPAD1(a0) VPAD1(a1) VPAD1(a2) VPAD1(a3) VPAD1(a4)
    virtual int Accept(int node, int ctx);      // vtable +0x14
    int unk_04[14];
    unsigned int *groupStart;                   // +0x3c
    int unk_40;
    int unk_44;
    unsigned short *groupNodes;                 // +0x48
    int unk_4c[4];
    int numNodes;                               // +0x5c
    int *runStart;                              // +0x60, parallel to groupNodes
    int unk_64;
    int unk_68;
    unsigned short *runItems;                   // +0x6c
    int unk_70;
    int unk_74;
    int *itemBase;                              // +0x78, per node
    int unk_7c[3];
    unsigned int *usedBits;                     // +0x88
    int GroupBegin(int g) const { return groupStart[g] & 0x7fffffff; }
    int GroupSize(int g) const { return GroupBegin(g + 1) - GroupBegin(g); }
    int Gather(int group, GatherOut *out, int ctx);
    void GatherNode(int group, unsigned int node, GatherOut *out);  // 009ae230
};

#endif
