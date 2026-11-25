#ifndef TYPES_VIDSTREAM_H
#define TYPES_VIDSTREAM_H

// A named entry (64 bytes) of a vidSTREAM_TABLE. Only the name is known.
struct vidSTREAM {
    const char *name;                           // +0x00
    int unk_04[15];                             // +0x04
};

#endif
