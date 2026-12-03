#ifndef TYPES_VTXENTRY_H
#define TYPES_VTXENTRY_H

// An entry of vidDRIVER::entries (vidDRIVER::entrySize bytes each) with its 64-bit flags.
// Placeholder name; members only as far as used.
struct VtxEntry {
    int unk_00[2];                              // +0x00 unknown
    int width;                                  // +0x08 (viewport of vidDRIVER::vf22)
    int height;                                 // +0x0c
    int unk_10[2];                              // +0x10 unknown
    __int64 flags;                              // +0x18 (set by vidDRIVER::vf08)
};

#endif
