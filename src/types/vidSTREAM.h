#ifndef TYPES_VIDSTREAM_H
#define TYPES_VIDSTREAM_H
#include "vidSTREAM_DATA.h"

// An entry (64 bytes) of a vidSTREAM_TABLE. The first field points to the stream's data:
// vidPASS::vf02 (007a74a0) tests its first byte (read as a name), vidODQ_TREE_LEAF_TEX::vf01
// (007cacd0) follows it to the leaf texels. Both views are kept until the type is known.
struct vidSTREAM {
    union {
        const char *name;                       // +0x00
        vidSTREAM_DATA *data;                   // +0x00
    };
    int unk_04[13];                             // +0x04
    unsigned short unk_38;                      // +0x38 (summed by Rec1cSum 009713c0)
    unsigned short unk_3a;
    unsigned short unk_3c;                      // +0x3c (summed by Rec1cSum 009713c0)
    unsigned short unk_3e;
};

#endif
