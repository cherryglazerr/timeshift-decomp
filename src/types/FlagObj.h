#ifndef TYPES_FLAGOBJ_H
#define TYPES_FLAGOBJ_H

// Owner of a 64-bit flag word (005c8880 / 005c88b0).
struct FlagObj {
    int unk_00[6];
    unsigned __int64 flags;                     // +0x18
    int Check();                                // 007009e0
};

#endif
