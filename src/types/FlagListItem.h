#ifndef TYPES_FLAGLISTITEM_H
#define TYPES_FLAGLISTITEM_H

// An element of FlagList (0097aa30): only bit 0 of the byte at +0x04 is saved.
struct FlagListItem {
    int unk_00;                                 // +0x00
    unsigned char flags;                        // +0x04
};

#endif
