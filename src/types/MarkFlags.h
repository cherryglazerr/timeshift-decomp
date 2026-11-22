#ifndef TYPES_MARKFLAGS_H
#define TYPES_MARKFLAGS_H

// Something an object holds on to; flag 2 at +8 marks it for release (00682a20).
struct MarkFlags {
    int unk_00;
    int unk_04;
    unsigned short flags;                       // +0x08
};

#endif
