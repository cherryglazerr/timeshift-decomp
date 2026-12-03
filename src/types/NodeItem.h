#ifndef TYPES_NODEITEM_H
#define TYPES_NODEITEM_H

// An item of NodeSet::items. Placeholder name; members only as far as used.
struct NodeItem {
    unsigned char unk_00[0xa8];                 // +0x00 unknown
    unsigned char kind;                         // +0xa8 (6: excluded by Gen_00d1e5d8::vf02)
};

#endif
