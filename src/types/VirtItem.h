#ifndef TYPES_VIRTITEM_H
#define TYPES_VIRTITEM_H

// PLACEHOLDER: the polymorphic elements of ItemListOwner's list (+0xe4). Slot 0 is the
// virtual destructor (called with 1: delete), slot 3 is called on every element before it is
// deleted (ItemListOwner::Clear 0098bf80). Class and vtable unknown.
struct VirtItem {
    virtual ~VirtItem();                        // slot 0
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();                        // slot 3
};

#endif
