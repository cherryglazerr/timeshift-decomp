#ifndef TYPES_INTLISTNODE_H
#define TYPES_INTLISTNODE_H

// PLACEHOLDER: a node of IntList (12 bytes, from operator new 007e45c0). The value is 4 bytes,
// copied from a reference; whether it is an int or a pointer is not known.
struct IntListNode {
    int value;                                  // +0x00
    IntListNode *next;                          // +0x04
    IntListNode *prev;                          // +0x08
    IntListNode(const int &v) : value(v), next(0), prev(0) {}
};

#endif
