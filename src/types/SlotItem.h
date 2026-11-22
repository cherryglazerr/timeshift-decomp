#ifndef TYPES_SLOTITEM_H
#define TYPES_SLOTITEM_H

// Owned by SlotStore; vtable slot 0 is the scalar deleting destructor.
struct SlotItem {
    virtual ~SlotItem();
};

#endif
