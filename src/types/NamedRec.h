#ifndef TYPES_NAMEDREC_H
#define TYPES_NAMEDREC_H

// An entry of NamedRecArray, sorted by its name (00963000). Placeholder name; the name's
// length is unknown.
struct NamedRec {
    int unk_00[12];                             // +0x00 unknown
    char name[4];                               // +0x30 (zero-terminated, longer in the game)
};

#endif
