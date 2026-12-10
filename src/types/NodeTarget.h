#ifndef TYPES_NODETARGET_H
#define TYPES_NODETARGET_H

// What a NodeLink points to (+0x0c): a polymorphic object whose slot 3 returns its kind; kind 7
// has two angles in radians at +0x104 / +0x108 (Gen_00d1e5d8 slot 25, 00925170). Placeholder
// name, vtable unknown; slots 0-2 unknown.
struct NodeTarget {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual int vf03();                         // slot 3: kind
    int unk_04[64];                             // +0x04 unknown
    float angle0;                               // +0x104
    float angle1;                               // +0x108
};

#endif
