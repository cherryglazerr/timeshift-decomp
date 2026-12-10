#ifndef TYPES_STRNODE_H
#define TYPES_STRNODE_H

// PLACEHOLDER: a 0x18-byte node with an owned name (apStrDup), linked in a circular list
// through +0x10 (StrNodeList::Add 009839d0).
struct StrNode {
    char *name;                                 // +0x00
    int unk_04;                                 // +0x04
    int unk_08;                                 // +0x08
    int unk_0c;                                 // +0x0c
    StrNode *next;                              // +0x10
    int unk_14;                                 // +0x14
    StrNode()
    {
        name = 0;
        unk_04 = 0;
        unk_08 = 0;
        unk_0c = 0;
        next = 0;
        unk_14 = 0;
    }
};

#endif
