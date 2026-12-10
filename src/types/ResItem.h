#ifndef TYPES_RESITEM_H
#define TYPES_RESITEM_H

// An item of ResHolder::handle (00987600, 00987680): polymorphic (slot 0 the deleting
// destructor, slot 3 called before deleting), bit 1 of +0x14 keeps it. Placeholder name, vtable
// unknown.
struct ResItem {
    virtual ~ResItem();
    virtual int vf01(int key);                  // slot 1 (FindItem 00987850: whether key matches)
    virtual int vf02(int a);                    // slot 2 (00987680 stops when it returns 0)
    virtual void vf03();                        // slot 3 (called before the item is deleted)
    virtual ResItem *vf04(int a);               // slot 4 (00987680 passes 1)
    int unk_04[3];                              // +0x04 unknown
    unsigned int kinds;                         // +0x10 (mask tested by FindItem 00987850)
    unsigned int flags;                         // +0x14 (bit 1: kept by 00987600)
    bool IsKept() const { return (flags >> 1) & 1; }
    bool HasKind(unsigned int m) const { return (kinds & m) != 0; }
};

#endif
