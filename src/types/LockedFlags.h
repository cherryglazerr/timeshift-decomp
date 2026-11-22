#ifndef TYPES_LOCKEDFLAGS_H
#define TYPES_LOCKEDFLAGS_H

// 007a3b90
struct LockedFlags {
    int unk_00;
    unsigned int flags;                         // +0x04
    void SetFlag20(bool on);
};

#endif
