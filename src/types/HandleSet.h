#ifndef TYPES_HANDLESET_H
#define TYPES_HANDLESET_H
#include "../vpad.h"

// The object whose slot 3 releases one handle of list k (00794180). Placeholder name.
struct HandleReleaser {
    VPAD1(a0) VPAD1(a1) VPAD1(a2)
    virtual void Release(int list, void *handle);   // slot 3 (+0x0c)
};

// HandleSet's owner: the releaser at +0x64. Placeholder name.
struct HandleOwner {
    int unk_00[25];                             // +0x00 unknown
    HandleReleaser *releaser;                   // +0x64
};

// A 40-byte entry with a handle at +0x1c. Placeholder name.
struct HandleEntry {
    int unk_00[7];                              // +0x00 unknown
    void *handle;                               // +0x1c
    int unk_20[2];                              // +0x20 unknown
};

// An array of HandleEntry (data, count, capacity). Placeholder name.
struct HandleList {
    HandleEntry *data;                          // +0x00
    int count;                                  // +0x04
    int capacity;                               // +0x08
};

// Two handle lists whose handles ReleaseHandles (00794180) gives back. Placeholder name.
struct HandleSet {
    HandleOwner *owner;                         // +0x00
    int unk_04[7];                              // +0x04 unknown
    HandleList lists[2];                        // +0x20
    int unk_38[9];                              // +0x38 unknown
    int unk_5c;                                 // +0x5c (cleared by ReleaseHandles)
};

#endif
