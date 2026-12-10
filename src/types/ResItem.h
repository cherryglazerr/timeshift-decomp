#ifndef TYPES_RESITEM_H
#define TYPES_RESITEM_H

// An item of ResHolder::handle (00987600, 00987680): polymorphic (slot 0 the deleting
// destructor, slot 3 called before deleting), bit 1 of +0x14 keeps it. Placeholder name, vtable
// unknown.
struct ResItem {
    virtual ~ResItem();
    virtual void vf01();
    virtual int vf02(int a);                    // slot 2 (00987680 stops when it returns 0)
    virtual void vf03();                        // slot 3 (called before the item is deleted)
    virtual ResItem *vf04(int a);               // slot 4 (00987680 passes 1)
    int unk_04[4];                              // +0x04 unknown
    unsigned int flags;                         // +0x14 (bit 1: kept by 00987600)
    bool IsKept() const { return (flags >> 1) & 1; }
};

#endif
