#ifndef TYPES_PANELNODE_H
#define TYPES_PANELNODE_H

// 00504a50
struct PanelNode {
    int unk_00[52];
    int *buffer;                                // +0xd0
    ~PanelNode();
};

#endif
